/*************************************************************************************
文件名：uninit_var_1.c
规则号：SAGA UNINIT_VAR_S
规则描述：使用未初始化变量
级别：——
内容：UNINIT_VAR_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include "UNINIT_VAR_S-3-3.h"

/*************************************************************************************
函数名：func_uvar_1_n
合规性：不合规
用例描述：Positive: two conditional stores into an uninitialized scalar reached
**************************************************************************************/
extern int uvar_1n_blend(int v, int k, int mode);

int func_uvar_1_n(void) {
    static volatile int uvar_1n_a_seed;
    int a = uvar_1n_a_seed;
    static volatile int uvar_1n_b_seed;
    int b = uvar_1n_b_seed;
    static volatile int uvar_1n_mode_seed;
    int mode = uvar_1n_mode_seed;
    int acc;            /* never initialized */
    int *p = &acc;
    int *q = p;         /* second alias level */

    if (a > 0)
    {
        *q = a;         /* store through the alias */
    }
    if (b > 0)
    {
        acc = b;        /* store through the base name */
    }

    return uvar_1n_blend(*q, a + b, mode);   /* sink: *q may be uninitialized */  /* 不合规 */
}

/*************************************************************************************
函数名：func_uvar_1_y
合规性：合规
用例描述：Negative (path-condition unreachability + aliasing): the only read of the
**************************************************************************************/
extern int uvar_1y_tone(int v);

int func_uvar_1_y(void) {
    static volatile int uvar_1y_a_seed;
    int a = uvar_1y_a_seed;
    int x;
    int *p = &x;
    int *q = p;         /* alias of x */
    int guard = 3;

    if (guard == 0)     /* statically false: dead branch */
    {
        return uvar_1y_tone(*q);        /* unreachable uninitialized read */
    }

    x = a + 1;          /* every reaching path initializes x */

    return uvar_1y_tone(*q);    /* safe: x is initialized here */
}

/*************************************************************************************
函数名：func_uvar_2_n
合规性：不合规
用例描述：Positive: uninitialized struct member read through a pointer alias, with
**************************************************************************************/
struct uvar_2n_Pair
{
    int a;
    int b;
};

extern int uvar_2n_use_pair(int a, int b);

int func_uvar_2_n(void) {
    static volatile int uvar_2n_flag_seed;
    int flag = uvar_2n_flag_seed;
    static volatile int uvar_2n_seed_seed;
    int seed = uvar_2n_seed_seed;
    struct uvar_2n_Pair s;      /* s.b never initialized */
    struct uvar_2n_Pair *p = &s;
    struct uvar_2n_Pair *q = p; /* alias of the aggregate */

    if (flag > 0)
    {
        q->a = seed;
    }

    return uvar_2n_use_pair(q->a, q->b);   /* sink: q->b is uninitialized */  /* 不合规 */
}

/*************************************************************************************
函数名：func_uvar_2_y
合规性：合规
用例描述：Negative (guard makes the suspect path unreachable): the early-return
**************************************************************************************/
extern int uvar_2y_scale(int v);

int func_uvar_2_y(void) {
    static volatile int uvar_2y_a_seed;
    int a = uvar_2y_a_seed;
    int acc;            /* would be uninitialized only if we fell through */
    int *p = &acc;
    int *q = p;         /* alias */

    if (a == 0)
    {
        return uvar_2y_scale(a);        /* leaves before the uninitialized read */
    }

    acc = a * 2;        /* reached whenever a != 0 */

    return uvar_2y_scale(*q);   /* safe: guarded path guarantees initialization */
}

/*************************************************************************************
函数名：func_uvar_3_n
合规性：不合规
用例描述：Positive: uninitialized array slot read through a two-level pointer alias.
**************************************************************************************/
extern int uvar_3n_allow(int n);
extern int uvar_3n_mix(int v, int w);

int func_uvar_3_n(void) {
    static volatile int uvar_3n_n_seed;
    int n = uvar_3n_n_seed;
    int a[3];
    int *p = &a[1];
    int *q = p;         /* alias to the array element */

    if (uvar_3n_allow(n))
    {
        a[1] = n;       /* conditional store, may be skipped */
    }

    return uvar_3n_mix(*q, a[2]);   /* sink: *q and a[2] possibly uninitialized */  /* 不合规 */
}

/*************************************************************************************
函数名：func_uvar_3_y
合规性：合规
用例描述：Negative (aliasing where the alias target is initialized on all paths):
**************************************************************************************/
extern int uvar_3y_fold(int v);

int func_uvar_3_y(void) {
    static volatile int uvar_3y_flag_seed;
    int flag = uvar_3y_flag_seed;
    static volatile int uvar_3y_a_seed;
    int a = uvar_3y_a_seed;
    int x;
    int *p = &x;
    int *q = p;         /* alias of x */

    if (flag > 0)
    {
        *q = a;         /* write through alias */
    }
    else
    {
        *q = -a;        /* write through alias on the other path too */
    }

    return uvar_3y_fold(*q);    /* safe: x initialized on every path */
}

/*************************************************************************************
函数名：func_uvar_4_n
合规性：不合规
用例描述：Positive: the possibly-uninitialized variable lives in lib.c and is read
**************************************************************************************/
extern int uvar_4n_partial_read(int flag, int v);

int func_uvar_4_n(void) {
    static volatile int uvar_4n_v_seed;
    int v = uvar_4n_v_seed;
    static volatile int uvar_4n_flag_seed;
    int flag = uvar_4n_flag_seed;
    int base = v + 1;
    if (flag > 4)
    {
        base = v * 2;
    }
    return uvar_4n_partial_read(flag, base);
}

/*************************************************************************************
函数名：func_uvar_4_y
合规性：合规
用例描述：Negative (aliasing where the alias target is initialized on all paths):
**************************************************************************************/
extern int uvar_4y_sample(int pv, int qv);

int func_uvar_4_y(void) {
    static volatile int uvar_4y_flag_seed;
    int flag = uvar_4y_flag_seed;
    static volatile int uvar_4y_seed_seed;
    int seed = uvar_4y_seed_seed;
    int b;                  /* b uninitialized until written below */
    int safe;
    int *p = &b;
    int *q = p;             /* alias of b */

    safe = seed + 1;        /* safe is fully initialized */

    if (flag > 0)
    {
        *q = seed;          /* b initialized through the alias */
        p = &safe;          /* p retargeted onto an initialized object */
    }
    else
    {
        *q = seed + 1;      /* b initialized on the other arm too */
    }

    return uvar_4y_sample(*p, *q);  /* safe: both pointees initialized on all paths */
}

/*************************************************************************************
函数名：func_uvar_5_n
合规性：不合规
用例描述：Positive: accumulator only written on some loop iterations, then read
**************************************************************************************/
extern int uvar_5n_rounds(int n);
extern int uvar_5n_charge(int v, int n);

int func_uvar_5_n(void) {
    static volatile int uvar_5n_n_seed;
    int n = uvar_5n_n_seed;
    static volatile int uvar_5n_limit_seed;
    int limit = uvar_5n_limit_seed;
    int acc;            /* never initialized */
    int *p = &acc;
    int *q = p;         /* alias chain */
    int i;

    for (i = 0; i < uvar_5n_rounds(n); i++)
    {
        if (limit > i)
        {
            *q = i;     /* only stored while the guard holds */
        }
    }

    return uvar_5n_charge(*q, i);   /* sink: *q possibly uninitialized */  /* 不合规 */
}

/*************************************************************************************
函数名：func_uvar_5_y
合规性：合规
用例描述：Negative (constant-folded unreachable branch): the inner block holding the
**************************************************************************************/
extern int uvar_5y_emit(int v);

int func_uvar_5_y(void) {
    static volatile int uvar_5y_a_seed;
    int a = uvar_5y_a_seed;
    int acc;
    int *p = &acc;
    int *q = p;         /* alias of acc */
    int gate = 0;

    acc = a * 3;        /* initialized before any reachable use */

    if (gate)           /* constant 0: entire block unreachable */
    {
        int tmp;        /* uninitialized, but never reached */
        return uvar_5y_emit(tmp + *q);	/* 合规 */
    }

    return uvar_5y_emit(*q);    /* safe: acc initialized above */
}
