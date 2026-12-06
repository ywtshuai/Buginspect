/*************************************************************************************
文件名：heap_overflow_2.h
规则号：SAGA HEAP_OVERFLOW_S
规则描述：堆写入向上溢出
级别：——
内容：HEAP_OVERFLOW_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef HEAP_OVERFLOW_2_H
#define HEAP_OVERFLOW_2_H

struct heapovf_11n_frame;
struct heapovf_11y_frame;

int heapovf_11n_helper_entry(int base);
int heapovf_11y_helper_entry(int base);

#endif /* HEAP_OVERFLOW_2_H */
