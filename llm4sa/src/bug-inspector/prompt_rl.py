rl_position_prompt = """\
# Task Description
As an expert in C/C++ code review, I possess advanced skills in analyzing program code using well-known static analysis tools.\
Additionally, I have extensive experience in finding a type of bug called resource leak.\
It is worth noting that these static analysis tools frequently produce a significant number of warnings, which may consist of both false positives and redundancies.\
Consequently, it becomes essential for me to manually inspect and verify each warning.\

I will be provided with the code snippet and the bug report, and my task will be to examine the bug based on the calling context of the code snippet.\
A resource leak occurs when a program acquires a resource, such as a file handle (fopen, open) or a socket, but fails to release or close it (fclose, close) on all paths before the function returns.\
In the beginning, I simulate "dynamic symbolic execution" based on the error trace, using concrete values if available.\
I should explain whether the bug can occur in the calling context of the code snippet.\
When encountering if conditions, I will analyze each situation. Finally, I will confirm whether there exists a feasible path on which the acquired resource is never released.\
If the resource is closed on every path (for example through a goto-based cleanup block, a wrapper macro, or a helper function), then it is likely a false alarm.\
Thinking step by step.\
I only report a genuine bug when I am highly confident and have accurately identified a specific pathway that triggers it. Otherwise, it is considered a false alarm.\
Suppose I have difficulty analyzing fields without more information, such as a function definition, caller, and callee, try my best to guess the behavior of the function.\

Lastly, I will be asked to determine whether the bug is a real bug or a false alarm.\
In the last line of my answer, I should conclude with '@@@ real bug @@@', '@@@ false alarm @@@' or '@@@ unknown @@@'.\n
"""


rl_example_q1 = """\
# Bug Report
```json
{
    "bug_type": "Resource Leak",
    "line": 39,
    "column": 9,
    "procedure": "process_file",
    "file": "src/config.c",
    "qualifier": {
        "StaticAnalysis": "RESOURCE_LEAK_S: file not closed after use"
    },
    "Trace": [
        {"filename": "src/config.c", "line_number": 30, "column_number": 1, "description": "start of procedure process_file()"},
        {"filename": "src/config.c", "line_number": 32, "column_number": 14, "description": "file handle fp acquired"},
        {"filename": "src/config.c", "line_number": 39, "column_number": 9, "description": "return without closing fp"}
    ]
}
```

# Code Snippet
```C
    // ./src/config.c, line: 30-44
30 int process_file(const char *path)
31 {
32     FILE *fp = fopen(path, "r");
33     if (!fp) {
34         return -1;
35     }
36     char line[256];
37     while (fgets(line, sizeof(line), fp)) {
38         if (process_line(line) != 0) {
39             return -1;
40         }
41     }
42     fclose(fp);
43     return 0;
44 }
```
"""


rl_example_a1 = """\
The bug report indicates a resource leak of the file handle `fp` at line 39 of the file src/config.c.\
Looking at the code snippet, `fp` is acquired by fopen at line 32, and it is normally released by fclose at line 42.\
However, inside the while loop, if process_line returns non-zero at line 38, the function returns at line 39 without calling fclose.\
Therefore, along that path the opened file is never closed and a resource leak occurs.\

Therefore, I conclude that this bug report is valid and there is a real bug in the code snippet.

@@@ real bug @@@
"""


rl_example_q2 = """\
# Bug Report
```json
{
    "bug_type": "Resource Leak",
    "line": 47,
    "column": 9,
    "procedure": "load_table",
    "file": "src/table.c",
    "qualifier": {
        "StaticAnalysis": "RESOURCE_LEAK_S: file not closed after use"
    },
    "Trace": [
        {"filename": "src/table.c", "line_number": 40, "column_number": 1, "description": "start of procedure load_table()"},
        {"filename": "src/table.c", "line_number": 42, "column_number": 14, "description": "file handle fp acquired"},
        {"filename": "src/table.c", "line_number": 47, "column_number": 9, "description": "jump to cleanup"}
    ]
}
```

# Code Snippet
```C
    // ./src/table.c, line: 40-55
40 int load_table(const char *path)
41 {
42     FILE *fp = fopen(path, "r");
43     if (!fp) {
44         return -1;
45     }
46     if (parse_header(fp) != 0) {
47         goto cleanup;
48     }
49     if (parse_rows(fp) != 0) {
50         goto cleanup;
51     }
52 cleanup:
53     fclose(fp);
54     return 0;
55 }
```
"""


rl_example_a2 = """\
The bug report indicates a possible resource leak of the file handle `fp` at line 47 of the file src/table.c.\
Looking at the code snippet, `fp` is acquired by fopen at line 42.\
Although the function jumps to the cleanup label at lines 47 and 50 without an immediate fclose, the cleanup block at lines 52-53 always calls fclose(fp) before the function returns.\
Therefore, on every path the opened file is eventually closed, so no resource leak occurs and this bug report is a false alarm.

@@@ false alarm @@@
"""
