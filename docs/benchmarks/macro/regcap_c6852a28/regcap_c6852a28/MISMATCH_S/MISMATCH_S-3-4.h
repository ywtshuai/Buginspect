/*************************************************************************************
文件名：mismatch_ops.h
规则号：SAGA MISMATCH_S
规则描述：内存申请与释放方式不匹配
级别：——
内容：纯 C 样例调用 C++ 分配/释放运算符的符号声明
**************************************************************************************/
#ifndef MISMATCH_OPS_H
#define MISMATCH_OPS_H

/* 为什么需要这个头文件：
 * MISMATCH_S（CWE-762 不匹配的内存管理例程）的本质是「分配族」与「释放族」错配，
 * 例如 new 分配却用 free 释放、malloc 分配却用 delete 释放。C++ 的 new/delete
 * 在纯 C 中无法书写，但引擎（SAGA）是按**链接符号**识别分配/释放族的，因此在
 * .c 文件里用 __asm__ 别名把 C 声明绑定到 C++ 运算符的符号即可：
 *   _Znwm  = operator new(size_t)
 *   _Znam  = operator new[](size_t)
 *   _ZdlPv = operator delete(void*)
 *   _ZdaPv = operator delete[](void*)
 * 这样全部样例保持纯 C（.c 文件、按 C 语义编译），又能真实触发 MISMATCH_S。
 * 链接时这几个符号由 libstdc++ 提供（Makefile 统一用 g++ 作 driver）。 */

#include <stddef.h>

extern void *mm_new(size_t size) __asm__("_Znwm");         /* operator new */
extern void *mm_new_array(size_t size) __asm__("_Znam");   /* operator new[] */
extern void mm_delete(void *p) __asm__("_ZdlPv");          /* operator delete */
extern void mm_delete_array(void *p) __asm__("_ZdaPv");    /* operator delete[] */

#endif /* MISMATCH_OPS_H */
