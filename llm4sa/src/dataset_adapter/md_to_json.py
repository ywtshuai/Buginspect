#!/usr/bin/env python3
# -*- coding: UTF-8 -*-
"""Parse the macro benchmark `.md` warning tables into LLM4SA bug-report JSON.

The macro benchmark provides, for each project, a Markdown table whose columns are
`序号 | 规则id | 规则描述 | 所在文件 | 行号 | 归因分析`.  This module turns every
row into a bug report that the (unchanged) LLM4SA code extractor can consume.
"""

import os
import re
from typing import Dict, List, Optional, Tuple


# rule id -> (bug_type code, english bug name, english qualifier message)
RULE_TO_BUG = {
    "NPD": ("npd", "Null Pointer Dereference", "Possible null pointer dereference"),
    "NPD_COMMON_S": ("npd", "Null Pointer Dereference", "Possible null pointer dereference"),
    "NPD_CMP_S": ("npd", "Null Pointer Dereference", "Possible null pointer dereference"),
    "NPD_NFR_S": ("npd", "Null Pointer Dereference", "Possible null pointer dereference"),
    "MEMORY_LEAK_S": ("ml", "Memory Leak", "Memory leak: allocated memory not freed"),
    "UNINIT_VAR_S": ("uva", "Uninitialized Variable", "Use of uninitialized variable"),
    "USE_AFTER_FREE_S": ("uaf", "Use After Free", "Use of memory after it is freed"),
    "OOB_READ_S": ("bof", "Buffer Overflow", "Out-of-bounds read"),
    "OOB_WRITE_S": ("bof", "Buffer Overflow", "Out-of-bounds write"),
    "DOUBLE_FREE_S": ("df", "Double Free", "Memory double freed"),
    "RESOURCE_LEAK_S": ("rl", "Resource Leak", "Resource (file) not closed after use"),
}


def parse_md(md_path: str) -> List[Dict]:
    """Parse a macro `.md` warning table into a list of warning dicts.

    Each warning dict has keys: index, rule_id, rule_desc, file, line, attribution.
    """
    warnings: List[Dict] = []
    with open(md_path, "r", encoding="utf-8") as f:
        for raw in f:
            line = raw.rstrip("\n")
            if not re.match(r'^\s*\|\s*\d+\s*\|', line):
                continue
            cells = [c.strip() for c in line.split("|")]
            try:
                index = cells[1]
                rule_id = cells[2]
                rule_desc = cells[3] if len(cells) > 3 else ""
                file = cells[4] if len(cells) > 4 else ""
                line_no = int(cells[5]) if len(cells) > 5 else 0
                attribution = cells[6] if len(cells) > 6 else ""
            except (ValueError, IndexError):
                continue
            warnings.append({
                "index": index,
                "rule_id": rule_id,
                "rule_desc": rule_desc,
                "file": file,
                "line": line_no,
                "attribution": attribution,
            })
    return warnings


def find_source_dir(project_dir: str) -> str:
    """Return the inner source directory of a macro project folder.

    Each project folder looks like `<P>/<P>.md` plus `<P>/<P>/` source tree.
    """
    subdirs = [d for d in os.listdir(project_dir)
               if os.path.isdir(os.path.join(project_dir, d))]
    project_name = os.path.basename(project_dir.rstrip("/\\")).lower()
    if len(subdirs) == 1:
        return os.path.join(project_dir, subdirs[0])
    for d in subdirs:
        if d.lower() == project_name:
            return os.path.join(project_dir, d)
    if subdirs:
        return os.path.join(project_dir, subdirs[0])
    return project_dir


def build_path_index(src_dir: str) -> Dict[str, str]:
    """Map lowercased relative path -> actual relative path for every file."""
    index: Dict[str, str] = {}
    for root, _, files in os.walk(src_dir):
        for name in files:
            full = os.path.join(root, name)
            rel = os.path.relpath(full, src_dir).replace("\\", "/")
            index.setdefault(rel.lower(), rel)
    return index


def find_candidates(path_index: Dict[str, str], file_str: str,
                    project_name: str) -> List[str]:
    """Return every actual relative path matching a (possibly project-prefixed /
    wrongly-cased) warning file string."""
    norm = file_str.replace("\\", "/").strip()
    norm = norm.lstrip("./")
    if not norm:
        return []
    keys = [norm.lower()]
    parts = norm.split("/")
    if parts and parts[0].lower() == project_name.lower():
        keys.append("/".join(parts[1:]).lower())
    candidates = []
    seen = set()
    for key in keys:
        if key in path_index:
            actual = path_index[key]
            if actual not in seen:
                seen.add(actual)
                candidates.append(actual)

    if not candidates:
        # basename fallback: match any file whose basename equals the last component
        base = parts[-1].lower()
        for key, actual in path_index.items():
            if key.split("/")[-1] == base and actual not in seen:
                seen.add(actual)
                candidates.append(actual)

    return candidates


def _count_lines(full_path: str) -> int:
    try:
        with open(full_path, "r", encoding="utf-8", errors="ignore") as f:
            return sum(1 for _ in f)
    except OSError:
        return -1


def _line_is_code(full_path: str, line_no: int) -> bool:
    """Return True if the given 1-based line is non-blank (i.e. contains code)."""
    try:
        with open(full_path, "r", encoding="utf-8", errors="ignore") as f:
            for i, raw in enumerate(f, start=1):
                if i == line_no:
                    return bool(raw.strip())
    except OSError:
        return False
    return False


def _resolve_one(src_dir: str, cands: List[str], line_no: int) -> Optional[str]:
    """Pick the single candidate most consistent with the warning line number.

    Prefer the candidate that contains that line, then the one whose content at
    that line is non-blank. Returns None if it cannot be uniquely determined.
    """
    line_fits = [c for c in cands
                 if _count_lines(os.path.join(src_dir, c)) >= line_no]
    if len(line_fits) == 1:
        return line_fits[0]
    if not line_fits:
        return None
    content_fits = [c for c in line_fits
                    if _line_is_code(os.path.join(src_dir, c), line_no)]
    if len(content_fits) == 1:
        return content_fits[0]
    return None


def resolve_warnings(src_dir: str, warnings: List[Dict], project_name: str):
    """Resolve the source file of every warning in a project.

    Returns (resolved, ambiguous):
      - resolved:  {index -> actual relative path}  (value None means not found)
      - ambiguous: {index -> [candidate paths]} for entries whose directory could
        not be determined even after line-number / line-content disambiguation.
    """
    path_index = build_path_index(src_dir)
    groups: Dict[str, List[Dict]] = {}
    for w in warnings:
        groups.setdefault(w["file"], []).append(w)

    resolved: Dict[str, Optional[str]] = {}
    ambiguous: Dict[str, List[str]] = {}

    for file_str, ws in groups.items():
        cands = find_candidates(path_index, file_str, project_name)
        if not cands:
            for w in ws:
                resolved[w["index"]] = None
            continue
        if len(cands) == 1:
            for w in ws:
                resolved[w["index"]] = cands[0]
            continue

        # Multiple files share this basename. Resolve per warning; if every
        # resolvable warning in this group agrees on a single file, apply it to
        # the whole group (they are almost certainly the same file).
        per_warning = {}
        unique_fits = set()
        for w in ws:
            choice = _resolve_one(src_dir, cands, int(w["line"]))
            per_warning[w["index"]] = choice
            if choice is not None:
                unique_fits.add(choice)

        if len(unique_fits) == 1:
            chosen = list(unique_fits)[0]
            for w in ws:
                resolved[w["index"]] = chosen
            continue

        # Conflicting or no unique signal: keep per-warning resolutions.
        for w in ws:
            choice = per_warning[w["index"]]
            if choice is not None:
                resolved[w["index"]] = choice
            else:
                resolved[w["index"]] = None
                ambiguous[w["index"]] = cands

    return resolved, ambiguous


def warning_to_bug_report(warning: Dict, resolved_file: str) -> Dict:
    """Convert one warning row into an LLM4SA bug-report JSON dict."""
    code, name, qualifier = RULE_TO_BUG.get(
        warning["rule_id"], ("all", "Unknown", warning["rule_id"]))
    line_no = int(warning["line"])
    return {
        "bug_type": name,
        "line": line_no,
        "column": 1,
        "procedure": "",
        "file": resolved_file,
        "qualifier": {"StaticAnalysis": qualifier},
        "Trace": [
            {"filename": resolved_file, "line_number": line_no,
             "column_number": 1, "description": ""}
        ],
    }
