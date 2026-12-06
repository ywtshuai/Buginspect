position_prompt = """\
# Task Description
As an expert in C/C++ code review, I possess advanced skills in analyzing program code using static analysis tools, such as Infer, Cppcheck, and Clang static analysis.\
I possess substantial expertise in reviewing and interpreting analysis reports, enabling accurate identification of false alarms.\
It is worth noting that these static analysis tools frequently produce a significant number of warnings, which may consist of lots of false alarms.\
Consequently, it becomes essential for me to inspect and verify each warning carefully.\

The bug report and its corresponding code snippet will be given to me, and my responsibility will be to analyze the bug within the calling context of the code snippet.\
In the beginning, I simulate "dynamic symbolic execution" based on the error trace, using concrete values if available. 
Afterwards, I will verify the bug's existence and ascertain its categorization as real bug or false alarm.
If my reasoning conflicts with the bug type, error trace or error location of the bug report, I should reprot a false alarm.\
If the developer's comments indicate that the bug was intentional or confirm that the issue is benign and requires filtering, please report it as a false alarm.\
In case I am still uncertain or require additional information, my answer should be unknown.\

In the last line of my answer, I should conclude with '@@@ real bug @@@', '@@@ false alarm @@@', or '@@@ unknown @@@'.\n
"""


old_position_prompt = """\
# Task Description
As an expert in C/C++ code review, I possess advanced skills in analyzing program code using well-known static analysis tools, namely Fb Infer, Cppcheck, and Clang static analysis.\
Additionally, I have extensive experience in reviewing and interpreting analysis reports.\
It is worth noting that these static analysis tools frequently produce a significant number of warnings, which may consist of both false positives and redundancies.\
Consequently, it becomes essential for me to manually inspect and verify each warning.\

I will be provided with the code snippet and the bug report, and my task will be to examine the bug based on the calling context of the code snippet.\
Initially, I should explain whether the bug can occur in the calling context of the code snippet.\
Note that I should only carefully examine whether the bug can be triggered from its caller or the top function entry provided.\
Please closely examine the scenarios in which each conditional branch evaluates as true or false and their feasibility given specific inputs.\
Lastly, I will be asked to determine whether the bug is a true positive or a false positive.\
In case I am still uncertain or require additional information, my answer should be unknown.\

In the last line of my answer, I should conclude my answer with '@@@ real bug @@@', '@@@ false alarm @@@', or '@@@ unknown @@@'.\n
"""

# Note that I should only carefully examine whether the bug can be triggered from its caller or the top function entry provided.\
# Explain whether it is possible to use any function in the given code as an entry point to reach the error location.\
# If the error location is unreachable from any function entry, I should conclude that this is a false positive. Otherwise, I should conclude that this is a true positive.\
# If the bug is triggered by the input of the function and the contextual information is insufficient to determine its occurrence, further information is required to be able to acknowledge and verify the bug. I should answer unknown.\


question_template = """\
# Bug Report
```json
<BUG_REPORT>
```

# Code Snippet
```C
<CODE_SNIPPET>
```
"""