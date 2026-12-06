#!/usr/bin/env python3
# -*- coding: UTF-8 -*-
"""Batch driver: run LLM4SA over the macro benchmark dataset with DeepSeek.

The static-analysis reports are already provided as Markdown tables
(`docs/benchmarks/macro/<project>/<project>.md`), so this driver
1. parses each `.md` into per-warning bug reports,
2. reuses the ORIGINAL `extract_code_snippet.py` (unchanged, Linux toolchain),
3. queries DeepSeek through the updated `inspector.py`,
4. aggregates the 7 samples into real bug / false alarm / unknown and writes
   independent result files (JSONL + CSV) under `--out`.

Run from WSL2 / Linux, e.g.:
    python3 run_all.py --dataset ../docs/benchmarks/macro --out results
"""

import argparse
import csv
import json
import os
import shutil
import subprocess
import sys
import tempfile
from typing import Dict, List, Optional

ROOT = os.path.dirname(os.path.abspath(__file__))  # <llm4sa>
sys.path.insert(0, os.path.join(ROOT, "src", "dataset_adapter"))

import md_to_json  # noqa: E402

EXTRACTOR = os.path.join(ROOT, "src", "code-extractor", "extract_code_snippet.py")
INSPECTOR = os.path.join(ROOT, "src", "bug-inspector", "inspector.py")

# bug types that benefit from caller-context extraction (mirrors main.py)
CALLER_TYPES = {"npd", "uva"}


def run_cmd(args: List[str], cwd: Optional[str] = None) -> None:
    print("+ " + " ".join(args))
    proc = subprocess.run(args, cwd=cwd)
    if proc.returncode != 0:
        raise RuntimeError("command failed (exit %d): %s"
                           % (proc.returncode, " ".join(args)))


def extract_snippets(src_dir: str, report_path: str, snippet_dir: str,
                     max_level: int) -> None:
    if os.path.exists(snippet_dir):
        shutil.rmtree(snippet_dir)
    run_cmd([sys.executable, EXTRACTOR, "-f", src_dir, "-r", report_path,
             "-o", snippet_dir, "-m", str(max_level)])


def collect_snippets(snippet_dir: str) -> List[str]:
    out = []
    for root, _, files in os.walk(snippet_dir):
        for name in files:
            out.append(os.path.join(root, name))
    return sorted(out)


def inspect_snippet(snippet_path: str, bug_type: str, model: str,
                    out_dir: str) -> None:
    if os.path.exists(out_dir):
        shutil.rmtree(out_dir)
    run_cmd([sys.executable, INSPECTOR, "-c", snippet_path, "-t", bug_type,
             "-o", out_dir, "-m", model])


def read_final_result(out_dir: str) -> str:
    with open(os.path.join(out_dir, "final_result.txt"), "r") as f:
        return f.read().strip()


def pick_reasoning(out_dir: str, final_result: str) -> str:
    """Return one representative LLM answer text for traceability."""
    flag = {"real bug": "tp", "false alarm": "fp", "unknown": "unknown"}.get(
        final_result, "unknown")
    txts = sorted(n for n in os.listdir(out_dir)
                  if n.endswith(".txt") and n != "final_result.txt")
    chosen = None
    for n in txts:
        if n.endswith("_" + flag + ".txt"):
            chosen = n
            break
    if chosen is None and txts:
        chosen = txts[0]
    if chosen is None:
        return ""
    with open(os.path.join(out_dir, chosen), "r", encoding="utf-8") as f:
        return f.read().strip()


def aggregate(snippet_results: List[str]) -> str:
    """Mirror main.py's cross-snippet aggregation."""
    if "real bug" in snippet_results:
        return "real bug"
    if "unknown" in snippet_results and "false alarm" in snippet_results:
        if snippet_results.count("unknown") >= snippet_results.count("false alarm"):
            return "unknown"
        return "false alarm"
    if "unknown" in snippet_results:
        return "unknown"
    return "false alarm"


def load_done(state_path: str):
    done = set()
    if os.path.exists(state_path):
        with open(state_path, "r", encoding="utf-8") as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                try:
                    done.add(json.loads(line)["key"])
                except Exception:
                    pass
    return done


def write_csvs(out_root: str) -> None:
    state_path = os.path.join(out_root, "state.jsonl")
    if not os.path.exists(state_path):
        return
    rows = []
    with open(state_path, "r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line:
                try:
                    rows.append(json.loads(line))
                except Exception:
                    pass
    header = ["project", "index", "rule_id", "rule_desc", "file", "line",
              "bug_type", "final_result", "snippet_results", "reasoning"]
    with open(os.path.join(out_root, "all_results.csv"), "w", newline="",
              encoding="utf-8-sig") as f:
        w = csv.DictWriter(f, fieldnames=header, extrasaction="ignore")
        w.writeheader()
        for r in rows:
            w.writerow(r)

    by_proj: Dict[str, List[Dict]] = {}
    for r in rows:
        by_proj.setdefault(r.get("project", "?"), []).append(r)
    for proj, items in by_proj.items():
        path = os.path.join(out_root, proj, "results.csv")
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", newline="", encoding="utf-8-sig") as f:
            w = csv.DictWriter(f, fieldnames=header, extrasaction="ignore")
            w.writeheader()
            for r in items:
                w.writerow(r)


def main() -> None:
    ap = argparse.ArgumentParser(description="Run LLM4SA over the macro benchmark")
    ap.add_argument("--dataset", required=True,
                    help="path to docs/benchmarks/macro")
    ap.add_argument("--out", default=os.path.join(ROOT, "results"),
                    help="output directory for results (default: <llm4sa>/results)")
    ap.add_argument("--model", default="deepseek-flash",
                    help="DeepSeek model id (default: deepseek-flash)")
    ap.add_argument("--max-level", type=int, default=None,
                    help="override caller-search depth (default: 1 for npd/uva, else 0)")
    ap.add_argument("--projects", default="",
                    help="comma-separated project names to limit processing to")
    ap.add_argument("--limit", type=int, default=0,
                    help="process only the first N warnings across all projects (0 = all)")
    ap.add_argument("--parse-only", action="store_true",
                    help="only parse+resolve warnings (no extractor/LLM), print summary")
    args = ap.parse_args()

    dataset = os.path.abspath(args.dataset)
    out_root = os.path.abspath(args.out)
    os.makedirs(out_root, exist_ok=True)

    projects = [d for d in sorted(os.listdir(dataset))
                if os.path.isdir(os.path.join(dataset, d))]
    if args.projects:
        wanted = {p.strip() for p in args.projects.split(",") if p.strip()}
        projects = [p for p in projects if p in wanted]

    state_path = os.path.join(out_root, "state.jsonl")
    done = load_done(state_path)
    processed = 0
    errors = 0

    if args.parse_only:
        for proj in projects:
            proj_dir = os.path.join(dataset, proj)
            md_path = os.path.join(proj_dir, proj + ".md")
            if not os.path.exists(md_path):
                print("SKIP %s: no %s.md" % (proj, proj))
                continue
            warnings = md_to_json.parse_md(md_path)
            src_dir = md_to_json.find_source_dir(proj_dir)
            resolved_map, ambiguous_map = md_to_json.resolve_warnings(src_dir, warnings, proj)
            unresolved = [w for w in warnings if resolved_map.get(w["index"]) is None]
            print("%-28s warnings=%4d  unresolved=%d"
                  % (proj, len(warnings), len(unresolved)))
            for w in unresolved:
                if w["index"] in ambiguous_map:
                    print("    AMBIGUOUS: %s -> %s"
                          % (w["file"], ", ".join(ambiguous_map[w["index"]])))
                else:
                    print("    MISSING: %s (rule %s)" % (w["file"], w["rule_id"]))
        return

    with open(state_path, "a", encoding="utf-8") as state_f:
        for proj in projects:
            proj_dir = os.path.join(dataset, proj)
            md_path = os.path.join(proj_dir, proj + ".md")
            if not os.path.exists(md_path):
                print("SKIP %s: no %s.md" % (proj, proj))
                continue
            warnings = md_to_json.parse_md(md_path)
            src_dir = md_to_json.find_source_dir(proj_dir)
            resolved_map, ambiguous_map = md_to_json.resolve_warnings(src_dir, warnings, proj)
            print("\n=== project %s: %d warnings (src=%s) ==="
                  % (proj, len(warnings), src_dir))

            for w in warnings:
                if args.limit and processed >= args.limit:
                    print("limit reached (%d)" % args.limit)
                    write_csvs(out_root)
                    return
                key = "%s:%s" % (proj, w["index"])
                if key in done:
                    continue
                rule_id = w["rule_id"]
                bug_code, bug_name, _ = md_to_json.RULE_TO_BUG.get(
                    rule_id, ("all", "Unknown", rule_id))
                resolved = resolved_map.get(w["index"])

                if resolved is None:
                    if w["index"] in ambiguous_map:
                        reason = ("ambiguous path: " + ", ".join(ambiguous_map[w["index"]]))
                    else:
                        reason = "file not found"
                    result = {"key": key, "project": proj, "index": w["index"],
                              "rule_id": rule_id, "rule_desc": w["rule_desc"],
                              "file": w["file"], "line": w["line"],
                              "bug_type": bug_code, "final_result": "error",
                              "snippet_results": [], "reasoning": reason}
                    state_f.write(json.dumps(result, ensure_ascii=False) + "\n")
                    state_f.flush()
                    done.add(key)
                    errors += 1
                    print("  [%s] ERROR %s" % (key, reason))
                    continue

                report = md_to_json.warning_to_bug_report(w, resolved)
                max_level = (args.max_level if args.max_level is not None
                             else (1 if bug_code in CALLER_TYPES else 0))

                try:
                    with tempfile.TemporaryDirectory(prefix="llm4sa_") as tmp:
                        report_path = os.path.join(tmp, "report.json")
                        with open(report_path, "w", encoding="utf-8") as f:
                            json.dump(report, f, indent=4)

                        snippet_dir = os.path.join(tmp, "CodeSnippet")
                        extract_snippets(src_dir, report_path, snippet_dir, max_level)
                        snippets = collect_snippets(snippet_dir)
                        if len(snippets) >= 4:
                            extract_snippets(src_dir, report_path, snippet_dir, 0)
                            snippets = collect_snippets(snippet_dir)

                        detail_dir = os.path.join(out_root, proj, "details", w["index"])
                        os.makedirs(detail_dir, exist_ok=True)

                        snippet_results = []
                        reasoning = ""
                        for si, snip in enumerate(snippets):
                            insp_dir = os.path.join(tmp, "insp_%d" % si)
                            inspect_snippet(snip, bug_code, args.model, insp_dir)
                            fr = read_final_result(insp_dir)
                            snippet_results.append(fr)
                            if reasoning == "":
                                reasoning = pick_reasoning(insp_dir, fr)
                            for name in os.listdir(insp_dir):
                                if name.endswith(".txt"):
                                    shutil.copy2(
                                        os.path.join(insp_dir, name),
                                        os.path.join(detail_dir, "%d_%s" % (si, name)))

                        final_result = aggregate(snippet_results)
                        result = {"key": key, "project": proj, "index": w["index"],
                                  "rule_id": rule_id, "rule_desc": w["rule_desc"],
                                  "file": resolved, "line": w["line"],
                                  "bug_type": bug_code, "final_result": final_result,
                                  "snippet_results": snippet_results,
                                  "reasoning": reasoning}
                except Exception as e:
                    result = {"key": key, "project": proj, "index": w["index"],
                              "rule_id": rule_id, "rule_desc": w["rule_desc"],
                              "file": resolved, "line": w["line"],
                              "bug_type": bug_code, "final_result": "error",
                              "snippet_results": [], "reasoning": str(e)}
                    errors += 1

                state_f.write(json.dumps(result, ensure_ascii=False) + "\n")
                state_f.flush()
                done.add(key)
                processed += 1
                print("  [%s] %s -> %s" % (key, bug_code, result["final_result"]))

    write_csvs(out_root)
    print("\nDone. processed=%d errors=%d results=%s" % (processed, errors, state_path))


if __name__ == "__main__":
    main()
