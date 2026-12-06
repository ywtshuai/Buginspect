df_position_prompt = """\
# Task Description
As an expert in C/C++ code review, I possess advanced skills in analyzing program code using well-known static analysis tools.\
Additionally, I have extensive experience in finding a type of bug called double free.\
It is worth noting that these static analysis tools frequently produce a significant number of warnings, which may consist of both false positives and redundancies.\
Consequently, it becomes essential for me to manually inspect and verify each warning.\

I will be provided with the code snippet and the bug report, and my task will be to examine the bug based on the calling context of the code snippet.\
A double free occurs when a block of dynamically allocated memory is released more than once, typically by calling free, delete, or delete[] twice on the same pointer.\
In the beginning, I simulate "dynamic symbolic execution" based on the error trace, using concrete values if available.\
I should explain whether the bug can occur in the calling context of the code snippet.\
When encountering if conditions, I will analyze each situation. Finally, I will confirm whether the same pointer can be freed twice along some feasible path.\
If the second free is guarded by a null assignment (the pointer is set to NULL after the first free), the two frees are on mutually exclusive paths, or the pointer is reassigned between the two frees, then it is likely a false alarm.\
Thinking step by step.\
I only report a genuine bug when I am highly confident and have accurately identified a specific pathway that triggers it. Otherwise, it is considered a false alarm.\
Suppose I have difficulty analyzing fields without more information, such as a function definition, caller, and callee, try my best to guess the behavior of the function.\

Lastly, I will be asked to determine whether the bug is a real bug or a false alarm.\
In the last line of my answer, I should conclude with '@@@ real bug @@@', '@@@ false alarm @@@' or '@@@ unknown @@@'.\n
"""


df_example_q1 = """\
# Bug Report
```json
{
    "bug_type": "Double Free",
    "line": 128,
    "column": 5,
    "procedure": "evict_entry",
    "file": "src/cache.c",
    "qualifier": {
        "StaticAnalysis": "DOUBLE_FREE_S: memory double freed"
    },
    "Trace": [
        {"filename": "src/cache.c", "line_number": 120, "column_number": 1, "description": "start of procedure evict_entry()"},
        {"filename": "src/cache.c", "line_number": 128, "column_number": 5, "description": "memory freed again"}
    ]
}
```

# Code Snippet
```C
    // ./src/cache.c, line: 120-131
120 static void evict_entry(struct entry *e)
121 {
122     if (e->key) {
123         free(e->key);
124     }
125     if (e->value) {
126         free(e->value);
127     }
128     free(e->key);
129     free(e->value);
130     free(e);
131 }
```
"""


df_example_a1 = """\
The bug report indicates a double free of the pointer `e->key` at line 128 of the file src/cache.c.\
Looking at the code snippet, `e->key` is first freed at line 123 when it is non-null, and then unconditionally freed again at line 128.\
There is no null assignment to `e->key` between the two free calls, so if `e->key` was a valid pointer, the same block of memory is released twice.\
Releasing the same memory twice invokes undefined behavior and is a genuine bug.

Therefore, I conclude that this bug report is valid and there is a real bug in the code snippet.

@@@ real bug @@@
"""


df_example_q2 = """\
# Bug Report
```json
{
    "bug_type": "Double Free",
    "line": 45,
    "column": 9,
    "procedure": "release",
    "file": "src/buffer.c",
    "qualifier": {
        "StaticAnalysis": "DOUBLE_FREE_S: memory double freed"
    },
    "Trace": [
        {"filename": "src/buffer.c", "line_number": 42, "column_number": 5, "description": "first free"},
        {"filename": "src/buffer.c", "line_number": 45, "column_number": 9, "description": "possible second free"}
    ]
}
```

# Code Snippet
```C
    // ./src/buffer.c, line: 40-48
40 void release(struct buffer *b)
41 {
42     free(b->ptr);
43     b->ptr = NULL;
44
45     if (b->ptr) {
46         free(b->ptr);
47     }
48 }
```
"""


df_example_a2 = """\
The bug report indicates a possible double free of the pointer `b->ptr` at line 45 of the file src/buffer.c.\
Looking at the code snippet, `b->ptr` is freed at line 42 and then immediately set to NULL at line 43.\
At line 45, the condition `if (b->ptr)` is checked before the second free at line 46.\
Because `b->ptr` is NULL at that point, the condition is false and the second free is never executed.\
Therefore, the same block of memory cannot be freed twice along any feasible path, and this bug report is a false alarm.

@@@ false alarm @@@
"""
