/*************************************************************************************
文件名：npd_cmp_2.h
规则号：SAGA NPD_CMP_S
规则描述：指针被 NULL 检查前或后解引用
级别：——
内容：NPD_CMP_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef NPD_CMP_2_H
#define NPD_CMP_2_H

struct npdcmp_1n_S;
struct npdcmp_1y_S;
struct npdcmp_2n_S;
struct npdcmp_2y_S;
struct npdcmp_3n_S;
struct npdcmp_3y_S;
struct npdcmp_4y_S;
struct npdcmp_5n_S;
struct npdcmp_5y_S;

int npdcmp_1n_npd_cmp_p01_rd(struct npdcmp_1n_S *p, int f);
int npdcmp_1y_npd_cmp_n01_rd(struct npdcmp_1y_S *p, int f);
int npdcmp_2n_npd_cmp_p02_rd(struct npdcmp_2n_S *p, int f);
int npdcmp_2y_npd_cmp_n02_rd(struct npdcmp_2y_S *p, int f);
int npdcmp_3n_npd_cmp_p03_rd(struct npdcmp_3n_S *p, int f);
int npdcmp_3y_npd_cmp_n03_rd(struct npdcmp_3y_S *p, int f);
int npdcmp_4n_npd_cmp_p04_helper(int f);
int npdcmp_4y_npd_cmp_n04_use(struct npdcmp_4y_S *r, int f);
int npdcmp_5n_npd_cmp_p05_rd(struct npdcmp_5n_S *p, int f);
int npdcmp_5y_npd_cmp_n05_use(struct npdcmp_5y_S *p, struct npdcmp_5y_S *q, int f);

#endif /* NPD_CMP_2_H */
