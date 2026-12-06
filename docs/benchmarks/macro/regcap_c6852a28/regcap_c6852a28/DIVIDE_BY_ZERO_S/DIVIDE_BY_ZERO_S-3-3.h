/*************************************************************************************
文件名：divide_by_zero_2.h
规则号：SAGA DIVIDE_BY_ZERO_S
规则描述：除零错误
级别：——
内容：DIVIDE_BY_ZERO_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef DIVIDE_BY_ZERO_2_H
#define DIVIDE_BY_ZERO_2_H

struct divzero_12n_frame;
struct divzero_12y_frame;

int divzero_11n_get_divisor(void);
int divzero_11y_get_divisor(void);
int divzero_12n_helper_entry(int base);
int divzero_12y_helper_entry(int base);
int divzero_13n_getdiv(void);
int divzero_14n_div_via_alias(int **d);
int divzero_14n_getdiv(void);
int divzero_14y_safe_divisor(void);
int divzero_15y_getn(void);
int divzero_17n_getdiv(void);
void divzero_15n_fill_divisor(int *out);
void divzero_17y_read_scale(int *out);

#endif /* DIVIDE_BY_ZERO_2_H */
