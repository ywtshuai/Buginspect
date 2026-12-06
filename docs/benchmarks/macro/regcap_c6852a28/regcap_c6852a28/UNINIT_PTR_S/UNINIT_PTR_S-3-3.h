/*************************************************************************************
文件名：uninit_ptr_2.h
规则号：SAGA UNINIT_PTR_S
规则描述：使用未初始化的指针
级别：——
内容：UNINIT_PTR_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef UNINIT_PTR_2_H
#define UNINIT_PTR_2_H

int uptr_1n_readv(int *p);
int uptr_1y_readv(int *p);
int uptr_2n_readv(int *p);
int uptr_2y_readv(int *p);
int uptr_3n_readv(int *p);
int uptr_3y_process(int *p, int mode);
int uptr_4y_readv_guarded(int *p);
int uptr_5n_deref_alias(int *incoming);
int uptr_5y_readv(int *p);
void uptr_4n_storeit(int *p, int v);

#endif /* UNINIT_PTR_2_H */
