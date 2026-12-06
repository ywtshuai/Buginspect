/*************************************************************************************
文件名：npd_common_2.h
规则号：SAGA NPD_COMMON_S
规则描述：空指针解引用
级别：——
内容：NPD_COMMON_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef NPD_COMMON_2_H
#define NPD_COMMON_2_H

struct npdcom_2y_S;
struct npdcom_3n_S;
struct npdcom_3y_S;
struct npdcom_4n_S;
struct npdcom_4y_S;
struct npdcom_5n_S;
struct npdcom_5y_S;

int npdcom_2y_guarded_use(struct npdcom_2y_S *p, int flag);
int npdcom_3n_use(struct npdcom_3n_S *p);
int npdcom_3y_raw_use(struct npdcom_3y_S *p);
int npdcom_4n_fetch(struct npdcom_4n_S *p);
int npdcom_4y_touch(struct npdcom_4y_S *p, int flag);
int npdcom_5n_relay(struct npdcom_5n_S *p);
int npdcom_5y_inspect(struct npdcom_5y_S *p, int flag);

#endif /* NPD_COMMON_2_H */
