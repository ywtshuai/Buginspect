/*************************************************************************************
文件名：uninit_var_2.h
规则号：SAGA UNINIT_VAR_S
规则描述：使用未初始化变量
级别：——
内容：UNINIT_VAR_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef UNINIT_VAR_2_H
#define UNINIT_VAR_2_H

int uvar_1n_blend(int v, int k, int mode);
int uvar_1y_tone(int v);
int uvar_2n_use_pair(int a, int b);
int uvar_2y_scale(int v);
int uvar_3n_allow(int n);
int uvar_3n_mix(int v, int w);
int uvar_3y_fold(int v);
int uvar_4n_partial_read(int flag, int v);
int uvar_4y_sample(int pv, int qv);
int uvar_5n_charge(int v, int n);
int uvar_5n_rounds(int n);
int uvar_5y_emit(int v);

#endif /* UNINIT_VAR_2_H */
