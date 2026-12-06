/*************************************************************************************
文件名：npd_common_1.c
规则号：SAGA NPD_COMMON_S
规则描述：空指针解引用
级别：——
内容：NPD_COMMON_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include "NPD_COMMON_S-3-3.h"
#include "NPD_COMMON_S-3-5.h"

/*************************************************************************************
函数名：func_npdcom_1_n
合规性：不合规
用例描述：NPD_COMMON_S_P01: null pointer reaches a write through a pointer alias chain.
**************************************************************************************/
struct npdcom_1n_S { int a; };

int func_npdcom_1_n(void) {
    static volatile int npdcom_1n_idx_seed;
    int idx = npdcom_1n_idx_seed;
    int *p = 0;
    int *q = p;              /* q aliases the null pointer p */
    q[3] = 1;                /* sink: null write through the alias */  /* 不合规 */
    return idx;
}

/*************************************************************************************
函数名：func_npdcom_1_y
合规性：合规
用例描述：NPD_COMMON_S_N01: the null dereference sits in a constant-false branch, so
**************************************************************************************/
struct npdcom_1y_S { int a; };

int func_npdcom_1_y(void) {
    static volatile int npdcom_1y_flag_seed;
    int flag = npdcom_1y_flag_seed;
    struct npdcom_1y_S *p = 0;
    int *alias = (int *)p;    /* alias of the null pointer */
    int acc = 0;
    if (0)                    /* constant false: body is dead */
    {
        *alias = 1;           /* never executed */
        acc = p->a;           /* never executed */
    }
    if (flag)
    {
        acc += 1;
    }
    return acc;	/* 合规 */
}

/*************************************************************************************
函数名：func_npdcom_2_n
合规性：不合规
用例描述：NPD_COMMON_S_P02: two-level alias chain plus a conditional null assignment.
**************************************************************************************/
struct npdcom_2n_S { int a; int b; };

void func_npdcom_2_n(void) {
    static volatile int npdcom_2n_flag_seed;
    int flag = npdcom_2n_flag_seed;
    static volatile unsigned long npdcom_2n_p_seed;
    struct npdcom_2n_S * p = (struct npdcom_2n_S *)(unsigned long)npdcom_2n_p_seed;
    struct npdcom_2n_S *q = p;
    struct npdcom_2n_S *r = q;         /* r aliases p through q */
    if (flag)
    {
        r = 0;               /* one path makes the alias null */
    }
    r->a = 3;                /* sink: dereference through the alias */  /* 不合规 */
}

/*************************************************************************************
函数名：func_npdcom_2_y
合规性：合规
用例描述：NPD_COMMON_S_N02 (main): a null-looking pointer is built in main and passed
**************************************************************************************/
struct npdcom_2y_S { int a; };

extern int npdcom_2y_guarded_use(struct npdcom_2y_S *p, int flag);

int func_npdcom_2_y(void) {
    struct npdcom_2y_S *base = 0;
    struct npdcom_2y_S *alias = base;   /* null-looking alias */
    return npdcom_2y_guarded_use(alias, 1);	/* 合规 */
}

/*************************************************************************************
函数名：func_npdcom_3_n
合规性：不合规
用例描述：NPD_COMMON_S_P03 (main): build an explicit null pointer and hand it to the
**************************************************************************************/
struct npdcom_3n_S { int a; };

extern int npdcom_3n_use(struct npdcom_3n_S *p);

int func_npdcom_3_n(void) {
    struct npdcom_3n_S *q = 0;
    return npdcom_3n_use(q);           /* null flows into use() defined in lib.c */
}

/*************************************************************************************
函数名：func_npdcom_3_y
合规性：合规
用例描述：NPD_COMMON_S_N03 (main): caller-side guard before the cross-file call.
**************************************************************************************/
struct npdcom_3y_S { int a; };

extern int npdcom_3y_raw_use(struct npdcom_3y_S *p);

int func_npdcom_3_y(void) {
    struct npdcom_3y_S *p = 0;
    struct npdcom_3y_S *alias = p;
    if (alias == 0)          /* caller-side guard */
    {
        return -1;	/* 合规 */
    }
    return npdcom_3y_raw_use(alias);   /* never called with null */
}

/*************************************************************************************
函数名：func_npdcom_4_n
合规性：不合规
用例描述：NPD_COMMON_S_P04 (main): alias a literal null pointer and pass the alias
**************************************************************************************/
struct npdcom_4n_S { int a; };

extern int npdcom_4n_fetch(struct npdcom_4n_S *p);

int func_npdcom_4_n(void) {
    struct npdcom_4n_S *p = 0;
    struct npdcom_4n_S *alias = p;     /* alias of the null pointer */
    return npdcom_4n_fetch(alias);     /* null alias crosses into lib.c */
}

/*************************************************************************************
函数名：func_npdcom_4_y
合规性：合规
用例描述：NPD_COMMON_S_N04 (main): the alias chain looks suspicious but ultimately
**************************************************************************************/
struct npdcom_4y_S { int a; };

extern int npdcom_4y_touch(struct npdcom_4y_S *p, int flag);

int func_npdcom_4_y(void) {
    struct npdcom_4y_S obj;
    struct npdcom_4y_S *p = &obj;      /* alias points at a real object */
    struct npdcom_4y_S *q = p;
    obj.a = 0;
    return npdcom_4y_touch(q, 1);	/* 合规 */
}

/*************************************************************************************
函数名：func_npdcom_5_n
合规性：不合规
用例描述：NPD_COMMON_S_P05 (main): null alias handed to a relay function which forwards
**************************************************************************************/
struct npdcom_5n_S { int a; };

extern int npdcom_5n_relay(struct npdcom_5n_S *p);

int func_npdcom_5_n(void) {
    struct npdcom_5n_S *base = 0;
    struct npdcom_5n_S *alias = base;
    return npdcom_5n_relay(alias);
}

/*************************************************************************************
函数名：func_npdcom_5_y
合规性：合规
用例描述：NPD_COMMON_S_N05 (main): a null-looking value is folded away and the alias
**************************************************************************************/
struct npdcom_5y_S { int a; };

extern int npdcom_5y_inspect(struct npdcom_5y_S *p, int flag);

int func_npdcom_5_y(void) {
    struct npdcom_5y_S obj;
    struct npdcom_5y_S *valid = &obj;
    struct npdcom_5y_S *p = valid;     /* alias of a valid object */
    int flag = 0;
    struct npdcom_5y_S *maybe = 0;
    if (flag)                /* constant-false: null branch is dead */
    {
        maybe = (struct npdcom_5y_S *)0;
    }
    if (p != 0)              /* guard: non-null side */
    {
        p->a = 2;
    }
    else
    {
        p = valid;           /* guard: null side re-points at valid object */
        p->a = 3;
    }
    return npdcom_5y_inspect(p, 1);	/* 合规 */
}
