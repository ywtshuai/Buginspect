/*************************************************************************************
文件名：improper_arg_offset_2.h
规则号：SAGA IMPROPER_ARG_OFFSET_S
规则描述：不正确的缓冲区参数偏移
级别：——
内容：IMPROPER_ARG_OFFSET_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef IMPROPER_ARG_OFFSET_2_H
#define IMPROPER_ARG_OFFSET_2_H

struct argoff_11n_frame;
struct argoff_11y_frame;

int argoff_11n_helper_entry(int base);
int argoff_11y_helper_entry(int base);

#endif /* IMPROPER_ARG_OFFSET_2_H */
