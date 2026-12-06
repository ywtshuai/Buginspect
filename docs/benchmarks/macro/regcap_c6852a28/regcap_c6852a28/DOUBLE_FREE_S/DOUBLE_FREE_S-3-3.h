/*************************************************************************************
文件名：double_free_2.h
规则号：SAGA DOUBLE_FREE_S
规则描述：双重释放
级别：——
内容：DOUBLE_FREE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef DOUBLE_FREE_2_H
#define DOUBLE_FREE_2_H

void dblfree_11n_helper_entry(int *p);
void dblfree_11y_helper_entry(int *p);

#endif /* DOUBLE_FREE_2_H */
