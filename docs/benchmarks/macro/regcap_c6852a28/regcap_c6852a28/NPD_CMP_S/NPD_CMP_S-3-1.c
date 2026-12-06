/*************************************************************************************
文件名：npd_cmp_1.c
规则号：SAGA NPD_CMP_S
规则描述：指针被 NULL 检查前或后解引用
级别：——
内容：NPD_CMP_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include "NPD_CMP_S-3-3.h"

/*************************************************************************************
函数名：func_npdcmp_1_n
合规性：不合规
用例描述：调用方：判空后把控制流标记 f 置位，再跨文件调用被调方
**************************************************************************************/
struct npdcmp_1n_S { int a; };
static struct S * npdcmp_1n_make(void)
{
    static volatile unsigned long npdcmp_1n_npdcmp_1n_make_seed;
    return (struct S *)(unsigned long)npdcmp_1n_npdcmp_1n_make_seed;
}
int npdcmp_1n_npd_cmp_p01_rd(struct npdcmp_1n_S *p, int f);

int func_npdcmp_1_n(void) {
    static volatile int npdcmp_1n_argc_seed;
    int argc = npdcmp_1n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_1n_S *p = npdcmp_1n_make();
    int f = argc > 1;
    if (p == 0)
    {
        f = 1;
    }
    return npdcmp_1n_npd_cmp_p01_rd(p, f);
}

/*************************************************************************************
函数名：func_npdcmp_1_y
合规性：合规
用例描述：调用方：同样在调用前判空返回，双重守卫
**************************************************************************************/
struct npdcmp_1y_S { int a; };
static struct S * npdcmp_1y_make(void)
{
    static volatile unsigned long npdcmp_1y_npdcmp_1y_make_seed;
    return (struct S *)(unsigned long)npdcmp_1y_npdcmp_1y_make_seed;
}
int npdcmp_1y_npd_cmp_n01_rd(struct npdcmp_1y_S *p, int f);

int func_npdcmp_1_y(void) {
    static volatile int npdcmp_1y_argc_seed;
    int argc = npdcmp_1y_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_1y_S *p = npdcmp_1y_make();
    int f = argc > 1;
    if (p == 0)
    {
        return -2;
    }
    return npdcmp_1y_npd_cmp_n01_rd(p, f);	/* 合规 */
}

/*************************************************************************************
函数名：func_npdcmp_2_n
合规性：不合规
用例描述：调用方：判空后置位控制流标记，跨文件传给被调方
**************************************************************************************/
struct npdcmp_2n_S { int a; };
static struct S * npdcmp_2n_make(void)
{
    static volatile unsigned long npdcmp_2n_npdcmp_2n_make_seed;
    return (struct S *)(unsigned long)npdcmp_2n_npdcmp_2n_make_seed;
}
int npdcmp_2n_npd_cmp_p02_rd(struct npdcmp_2n_S *p, int f);

int func_npdcmp_2_n(void) {
    static volatile int npdcmp_2n_argc_seed;
    int argc = npdcmp_2n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_2n_S *p = npdcmp_2n_make();
    int f = argc > 1;
    if (p == 0)
    {
        f = 1;
    }
    return npdcmp_2n_npd_cmp_p02_rd(p, f);
}

/*************************************************************************************
函数名：func_npdcmp_2_y
合规性：合规
用例描述：调用方：跨文件调用，被调方可疑分支已被常量守卫关闭
**************************************************************************************/
struct npdcmp_2y_S { int a; };
static struct S * npdcmp_2y_make(void)
{
    static volatile unsigned long npdcmp_2y_npdcmp_2y_make_seed;
    return (struct S *)(unsigned long)npdcmp_2y_npdcmp_2y_make_seed;
}
int npdcmp_2y_npd_cmp_n02_rd(struct npdcmp_2y_S *p, int f);

int func_npdcmp_2_y(void) {
    static volatile int npdcmp_2y_argc_seed;
    int argc = npdcmp_2y_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_2y_S *p = npdcmp_2y_make();
    return npdcmp_2y_npd_cmp_n02_rd(p, argc > 1);	/* 合规 */
}

/*************************************************************************************
函数名：func_npdcmp_3_n
合规性：不合规
用例描述：调用方：跨文件调用被调方，构造条件
**************************************************************************************/
struct npdcmp_3n_S { int a; };
static struct S * npdcmp_3n_make(void)
{
    static volatile unsigned long npdcmp_3n_npdcmp_3n_make_seed;
    return (struct S *)(unsigned long)npdcmp_3n_npdcmp_3n_make_seed;
}
int npdcmp_3n_npd_cmp_p03_rd(struct npdcmp_3n_S *p, int f);

int func_npdcmp_3_n(void) {
    static volatile int npdcmp_3n_argc_seed;
    int argc = npdcmp_3n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_3n_S *p = npdcmp_3n_make();
    int f = argc > 1;
    if (p == 0)
    {
        f = 1;
    }
    return npdcmp_3n_npd_cmp_p03_rd(p, f);
}

/*************************************************************************************
函数名：func_npdcmp_3_y
合规性：合规
用例描述：调用方：跨文件调用，被调方 else 分支保证非空
**************************************************************************************/
struct npdcmp_3y_S { int a; };
static struct S * npdcmp_3y_make(void)
{
    static volatile unsigned long npdcmp_3y_npdcmp_3y_make_seed;
    return (struct S *)(unsigned long)npdcmp_3y_npdcmp_3y_make_seed;
}
int npdcmp_3y_npd_cmp_n03_rd(struct npdcmp_3y_S *p, int f);

int func_npdcmp_3_y(void) {
    static volatile int npdcmp_3y_argc_seed;
    int argc = npdcmp_3y_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_3y_S *p = npdcmp_3y_make();
    return npdcmp_3y_npd_cmp_n03_rd(p, argc > 1);	/* 合规 */
}

/*************************************************************************************
函数名：func_npdcmp_4_n
合规性：不合规
用例描述：调用方：候选指针来自外部构造函数，控制流标记来自本库 helper，判空后仍解引用
**************************************************************************************/
struct npdcmp_4n_S { int a; };
static struct S * npdcmp_4n_make(void)
{
    static volatile unsigned long npdcmp_4n_npdcmp_4n_make_seed;
    return (struct S *)(unsigned long)npdcmp_4n_npdcmp_4n_make_seed;
}
int npdcmp_4n_npd_cmp_p04_helper(int f);

int func_npdcmp_4_n(void) {
    static volatile int npdcmp_4n_argc_seed;
    int argc = npdcmp_4n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_4n_S *p = npdcmp_4n_make();
    int f = npdcmp_4n_npd_cmp_p04_helper(argc);
    int x = 0;
    if (p == 0)
    {
        x = 1;
    }
    if (f)
    {
        x += p->a;  /* 不合规 */
    }
    return x;
}

/*************************************************************************************
函数名：func_npdcmp_4_y
合规性：合规
用例描述：调用方：p 指向栈对象（必然非空），另建别名 q 判空后传入，空路径不可达
**************************************************************************************/
struct npdcmp_4y_S { int a; };
int npdcmp_4y_npd_cmp_n04_use(struct npdcmp_4y_S *r, int f);

int func_npdcmp_4_y(void) {
    static volatile int npdcmp_4y_argc_seed;
    int argc = npdcmp_4y_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_4y_S s;
    s.a = 7;
    struct npdcmp_4y_S *p = &s;
    struct npdcmp_4y_S *q = p;
    if (q == 0)
    {
        return -1;
    }
    return npdcmp_4y_npd_cmp_n04_use(p, argc > 1);	/* 合规 */
}

/*************************************************************************************
函数名：func_npdcmp_5_n
合规性：不合规
用例描述：调用方：跨文件传入可能为空的指针并置位控制流标记
**************************************************************************************/
struct npdcmp_5n_S { int a; };
static struct S * npdcmp_5n_make(void)
{
    static volatile unsigned long npdcmp_5n_npdcmp_5n_make_seed;
    return (struct S *)(unsigned long)npdcmp_5n_npdcmp_5n_make_seed;
}
int npdcmp_5n_npd_cmp_p05_rd(struct npdcmp_5n_S *p, int f);

int func_npdcmp_5_n(void) {
    static volatile int npdcmp_5n_argc_seed;
    int argc = npdcmp_5n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_5n_S *p = npdcmp_5n_make();
    int f = argc > 1;
    if (p == 0)
    {
        f = 1;
    }
    return npdcmp_5n_npd_cmp_p05_rd(p, f);
}

/*************************************************************************************
函数名：func_npdcmp_5_y
合规性：合规
用例描述：调用方：p 与 q 是同一栈对象的别名，判空分支不可达，解引用合法
**************************************************************************************/
struct npdcmp_5y_S { int a; };
int npdcmp_5y_npd_cmp_n05_use(struct npdcmp_5y_S *p, struct npdcmp_5y_S *q, int f);

int func_npdcmp_5_y(void) {
    static volatile int npdcmp_5y_argc_seed;
    int argc = npdcmp_5y_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    struct npdcmp_5y_S s;
    s.a = 3;
    struct npdcmp_5y_S *p = &s;
    struct npdcmp_5y_S *q = p;
    return npdcmp_5y_npd_cmp_n05_use(p, q, argc > 1);	/* 合规 */
}
