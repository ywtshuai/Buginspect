# clib

| 序号 | 规则id | 规则描述 | 所在文件 | 行号 | 归因分析 |
| --- | --- | --- | --- | --- | --- |
| 1 | UNINIT_VAR_S | 使用未初始化变量 | clib/src/clib-configure.c | 281 |  |
| 2 | UNINIT_VAR_S | 使用未初始化变量 | clib/src/clib-build.c | 321 |  |
| 3 | UNINIT_VAR_S | 使用未初始化变量 | clib/src/clib-configure.c | 352 |  |
| 4 | NPD_COMMON_S | 空指针解引用 | clib/deps/list/list.c | 39 |  |
| 5 | NPD_COMMON_S | 空指针解引用 | clib/deps/commander/commander.c | 238 |  |
| 6 | NPD_COMMON_S | 空指针解引用 | clib/deps/list/list.c | 38 |  |
| 7 | NPD_COMMON_S | 空指针解引用 | clib/deps/commander/commander.c | 244 |  |
| 8 | NPD_COMMON_S | 空指针解引用 | clib/deps/wildcardcmp/wildcardcmp.c | 21 |  |
| 9 | DOUBLE_FREE_S | 双重释放 | clib/src/common/clib-package.c | 776 |  |
| 10 | DOUBLE_FREE_S | 双重释放 | clib/src/common/clib-package.c | 774 |  |
| 11 | MEMORY_LEAK_S | 有效生存期后未释放内存 | clib/deps/parson/parson.c | 915 |  |
| 12 | MEMORY_LEAK_S | 有效生存期后未释放内存 | clib/deps/parson/parson.c | 1197 |  |
| 13 | MEMORY_LEAK_S | 有效生存期后未释放内存 | clib/deps/parson/parson.c | 1106 |  |
| 14 | MEMORY_LEAK_S | 有效生存期后未释放内存 | clib/deps/gumbo-parser/tokenizer.c | 755 |  |
| 15 | MEMORY_LEAK_S | 有效生存期后未释放内存 | clib/deps/parson/parson.c | 640 |  |
| 16 | MEMORY_LEAK_S | 有效生存期后未释放内存 | clib/deps/gumbo-parser/parser.c | 2272 |  |
| 17 | MEMORY_LEAK_S | 有效生存期后未释放内存 | clib/deps/gumbo-parser/parser.c | 2992 |  |
| 18 | MEMORY_LEAK_S | 有效生存期后未释放内存 | clib/deps/gumbo-parser/utf8.c | 43 |  |
| 19 | OOB_READ_S | 越界读取 | clib/deps/hash/hash.h | 15 |  |
