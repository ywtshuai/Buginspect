/*************************************************************************************
文件名：uninit_ptr_1.c
规则号：SAGA UNINIT_PTR_S
规则描述：使用未初始化的指针
级别：——
内容：UNINIT_PTR_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include "UNINIT_PTR_S-3-3.h"

/*************************************************************************************
函数名：func_uptr_1_n
合规性：不合规
用例描述：UNINIT_PTR_S_P01 : positive (cross-file + aliasing)
**************************************************************************************/
int uptr_1n_readv(int *p);

int func_uptr_1_n(void) {
    static volatile int uptr_1n_flag_seed;
    int flag = uptr_1n_flag_seed;
    int *q;          /* never initialised            */
    int *r = q;      /* alias of the uninitialised q */  /* 不合规 */
    if (flag < 0)
    {
        return -1;
    }
    return uptr_1n_readv(r); /* dereference of the alias     */
}

/*************************************************************************************
函数名：func_uptr_1_y
合规性：合规
用例描述：UNINIT_PTR_S_N01 : negative (cross-file + unreachable path + aliasing)
**************************************************************************************/
int uptr_1y_readv(int *p);

int func_uptr_1_y(void) {
    static volatile int uptr_1y_flag_seed;
    int flag = uptr_1y_flag_seed;
    int a = 1;
    int *good = &a;

    if (0)
    {
        int *q;          /* uninitialised, but never reached */
        int *r = q;
        return uptr_1y_readv(r);
    }

    if (flag == 12345)
    {
        return 0;
    }
    return uptr_1y_readv(good);	/* 合规 */
}

/*************************************************************************************
函数名：func_uptr_2_n
合规性：不合规
用例描述：UNINIT_PTR_S_P02 : positive (cross-file + aliasing + path condition)
**************************************************************************************/
int uptr_2n_readv(int *p);

int func_uptr_2_n(void) {
    static volatile int uptr_2n_flag_seed;
    int flag = uptr_2n_flag_seed;
    int *sign;           /* may stay uninitialised */
    if (flag > 0)
    {
        sign = &flag;
    }
    int *r = sign;       /* alias of a possibly uninitialised pointer */  /* 不合规 */
    return uptr_2n_readv(r);
}

/*************************************************************************************
函数名：func_uptr_2_y
合规性：合规
用例描述：UNINIT_PTR_S_N02 : negative (cross-file + every reaching path assigns)
**************************************************************************************/
int uptr_2y_readv(int *p);

int func_uptr_2_y(void) {
    static volatile int uptr_2y_flag_seed;
    int flag = uptr_2y_flag_seed;
    int a = 1;
    int b = 2;
    int *p;
    if (flag)
    {
        p = &a;
    }
    else
    {
        p = &b;
    }
    int *r = p;          /* alias is definitely initialised here */
    return uptr_2y_readv(r);	/* 合规 */
}

/*************************************************************************************
函数名：func_uptr_3_n
合规性：不合规
用例描述：UNINIT_PTR_S_P03 : positive (cross-file + aliasing through a struct field)
**************************************************************************************/
struct uptr_3n_Holder { int *slot; };

int uptr_3n_readv(int *p);

int func_uptr_3_n(void) {
    static volatile int uptr_3n_flag_seed;
    int flag = uptr_3n_flag_seed;
    struct uptr_3n_Holder h;
    int a = 7;
    if (flag == 3)
    {
        h.slot = &a;
    }
    /* h.slot is uninitialised unless flag == 3 */
    int *alias = h.slot;  /* 不合规 */
    return uptr_3n_readv(alias);
}

/*************************************************************************************
函数名：func_uptr_3_y
合规性：合规
用例描述：UNINIT_PTR_S_N03 : negative (cross-file, dead branch in lib.c + aliasing)
**************************************************************************************/
int uptr_3y_process(int *p, int mode);

int func_uptr_3_y(void) {
    static volatile int uptr_3y_flag_seed;
    int flag = uptr_3y_flag_seed;
    int a = 4;
    int *good = &a;
    int *alias = good;      /* alias always initialised */
    if (flag == 77)
    {
        return 0;
    }
    return uptr_3y_process(alias, flag);	/* 合规 */
}

/*************************************************************************************
函数名：func_uptr_4_n
合规性：不合规
用例描述：UNINIT_PTR_S_P04 : positive (cross-file, write through uninitialised ptr)
**************************************************************************************/
void uptr_4n_storeit(int *p, int v);

void func_uptr_4_n(void) {
    static volatile int uptr_4n_flag_seed;
    int flag = uptr_4n_flag_seed;
    int *p;            /* never initialised */
    int *alias = p;    /* alias of the uninitialised pointer */  /* 不合规 */
    if (flag > 100)
    {
        return;
    }
    uptr_4n_storeit(alias, 5);
}

/*************************************************************************************
函数名：func_uptr_4_y
合规性：合规
用例描述：UNINIT_PTR_S_N04 : negative (called side null-checks after 0 init + alias)
**************************************************************************************/
int uptr_4y_readv_guarded(int *p);

int func_uptr_4_y(void) {
    static volatile int uptr_4y_flag_seed;
    int flag = uptr_4y_flag_seed;
    int *p = 0;         /* explicitly initialised to null */
    int *alias = p;
    if (flag > 0)
    {
        int a = 1;
        alias = &a;
    }
    return uptr_4y_readv_guarded(alias);	/* 合规 */
}

/*************************************************************************************
函数名：func_uptr_5_n
合规性：不合规
用例描述：UNINIT_PTR_S_P05 : positive (cross-file, alias built inside lib.c)
**************************************************************************************/
int uptr_5n_deref_alias(int *incoming);

int func_uptr_5_n(void) {
    static volatile int uptr_5n_flag_seed;
    int flag = uptr_5n_flag_seed;
    int *q;            /* never initialised */
    int *passed = q;  /* 不合规 */
    if (flag == -1)
    {
        return 0;
    }
    return uptr_5n_deref_alias(passed);
}

/*************************************************************************************
函数名：func_uptr_5_y
合规性：合规
用例描述：UNINIT_PTR_S_N05 : negative (cross-file, alias rebound on all paths)
**************************************************************************************/
int uptr_5y_readv(int *p);

int func_uptr_5_y(void) {
    static volatile int uptr_5y_flag_seed;
    int flag = uptr_5y_flag_seed;
    int a = 1;
    int b = 2;
    int *alias;
    if (flag > 0)
    {
        alias = &a;
    }
    else
    {
        alias = &b;
    }
    if (flag == 0)
    {
        return 0;
    }
    return uptr_5y_readv(alias);	/* 合规 */
}
