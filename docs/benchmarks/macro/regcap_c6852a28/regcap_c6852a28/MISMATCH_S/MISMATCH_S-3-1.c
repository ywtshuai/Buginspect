/*************************************************************************************
文件名：mismatch_1.c
规则号：SAGA MISMATCH_S
规则描述：内存申请与释放方式不匹配
级别：——
内容：MISMATCH_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "MISMATCH_S-3-4.h"
#include "MISMATCH_S-3-3.h"

/*************************************************************************************
函数名：func_mm_1_n
合规性：不合规
用例描述：MISMATCH_S case_001：new 分配却用 free 释放
**************************************************************************************/
typedef struct {
    int a;
    int b;
} mm_1n_BarObj;

int func_mm_1_n(void) {
    mm_1n_BarObj *ptr = (mm_1n_BarObj *)mm_new(sizeof(mm_1n_BarObj));   /* new 分配 */
    ptr->a = 1;
    ptr->b = 2;

    printf("[MAIN] a=%d b=%d\n", ptr->a, ptr->b);

    free(ptr);  /* 不合规 */           /* MISMATCH_S: new 分配却用 free 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_1_y
合规性：合规
用例描述：MISMATCH_S case_001：new 分配配对 delete 释放
**************************************************************************************/
typedef struct {
    int a;
    int b;
} mm_1y_BarObj;

int func_mm_1_y(void) {
    mm_1y_BarObj *ptr = (mm_1y_BarObj *)mm_new(sizeof(mm_1y_BarObj));   /* new 分配 */
    ptr->a = 1;
    ptr->b = 2;

    printf("[MAIN] a=%d b=%d\n", ptr->a, ptr->b);

    mm_delete(ptr);                     /* 修复: new 配对 delete */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_2_n
合规性：不合规
用例描述：MISMATCH_S case_002：malloc 分配却用 delete 释放
**************************************************************************************/
int func_mm_2_n(void) {
    int *p = (int *)malloc(sizeof(int));    /* malloc 分配 */
    if (p == NULL) {
        return -1;
    }
    *p = 42;

    printf("[MAIN] *p=%d\n", *p);

    mm_delete(p);  /* 不合规 */            /* MISMATCH_S: malloc 分配却用 delete 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_2_y
合规性：合规
用例描述：MISMATCH_S case_002：malloc 分配配对 free 释放
**************************************************************************************/
int func_mm_2_y(void) {
    int *p = (int *)malloc(sizeof(int));    /* malloc 分配 */
    if (p == NULL) {
        return -1;
    }
    *p = 42;

    printf("[MAIN] *p=%d\n", *p);

    free(p);                            /* 修复: malloc 配对 free */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_3_n
合规性：不合规
用例描述：MISMATCH_S case_003：new[] 分配数组却用标量 delete 释放
**************************************************************************************/
#define mm_3n_N3 10

int func_mm_3_n(void) {
    int *arr = (int *)mm_new_array(mm_3n_N3 * sizeof(int));   /* new[] 分配数组 */
    int i;

    for (i = 0; i < mm_3n_N3; i++) {
        arr[i] = i * i;
    }

    printf("[MAIN] arr[9]=%d\n", arr[mm_3n_N3 - 1]);

    mm_delete(arr);  /* 不合规 */          /* MISMATCH_S: new[] 应用 delete[] 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_3_y
合规性：合规
用例描述：MISMATCH_S case_003：new[] 分配配对 delete[] 释放
**************************************************************************************/
#define mm_3y_N3 10

int func_mm_3_y(void) {
    int *arr = (int *)mm_new_array(mm_3y_N3 * sizeof(int));   /* new[] 分配数组 */
    int i;

    for (i = 0; i < mm_3y_N3; i++) {
        arr[i] = i * i;
    }

    printf("[MAIN] arr[9]=%d\n", arr[mm_3y_N3 - 1]);

    mm_delete_array(arr);               /* 修复: new[] 配对 delete[] */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_4_n
合规性：不合规
用例描述：MISMATCH_S case_004：calloc 分配却用 delete 释放
**************************************************************************************/
int func_mm_4_n(void) {
    char *buf = (char *)calloc(64, sizeof(char));   /* calloc 分配 */
    if (buf == NULL) {
        return -1;
    }
    buf[0] = 'C';
    buf[1] = '\0';

    printf("[MAIN] buf=%s\n", buf);

    mm_delete(buf);  /* 不合规 */          /* MISMATCH_S: calloc 分配却用 delete 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_4_y
合规性：合规
用例描述：MISMATCH_S case_004：calloc 分配配对 free 释放
**************************************************************************************/
int func_mm_4_y(void) {
    char *buf = (char *)calloc(64, sizeof(char));   /* calloc 分配 */
    if (buf == NULL) {
        return -1;
    }
    buf[0] = 'C';
    buf[1] = '\0';

    printf("[MAIN] buf=%s\n", buf);

    free(buf);                          /* 修复: calloc 配对 free */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_5_n
合规性：不合规
用例描述：MISMATCH_S case_005：工厂 new 分配、调用方 free 释放（跨函数）
**************************************************************************************/
typedef struct {
    int   id;
    char *label;
} mm_5n_Resource;

/* 工厂函数: 使用 new 创建并返回对象 */
static mm_5n_Resource *mm_5n_resource_create(int id, const char *label) {
    mm_5n_Resource *r = (mm_5n_Resource *)mm_new(sizeof(mm_5n_Resource));
    r->id = id;
    r->label = (char *)label;
    return r;
}

int func_mm_5_n(void) {
    mm_5n_Resource *res = mm_5n_resource_create(9, "network");
    printf("[MAIN] id=%d label=%s\n", res->id, res->label);

    free(res);  /* 不合规 */           /* MISMATCH_S: new 分配却用 free 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_5_y
合规性：合规
用例描述：MISMATCH_S case_005：工厂 new 分配、调用方 delete 释放（跨函数）
**************************************************************************************/
typedef struct {
    int   id;
    char *label;
} mm_5y_Resource;

/* 工厂函数: 使用 new 创建并返回对象 */
static mm_5y_Resource *mm_5y_resource_create(int id, const char *label) {
    mm_5y_Resource *r = (mm_5y_Resource *)mm_new(sizeof(mm_5y_Resource));
    r->id = id;
    r->label = (char *)label;
    return r;
}

int func_mm_5_y(void) {
    mm_5y_Resource *res = mm_5y_resource_create(9, "network");
    printf("[MAIN] id=%d label=%s\n", res->id, res->label);

    mm_delete(res);                     /* 修复: 工厂 new 出的对象由调用方 delete 释放 */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_6_n
合规性：不合规
用例描述：MISMATCH_S case_006：工厂 new 构造对象、调用方 free 释放
**************************************************************************************/
typedef struct {
    int id;
    int state;
} mm_6n_Session;

/* 工厂: 使用 new 构造 Session 对象（原 C++ 类构造在此以显式赋值等价表达） */
static mm_6n_Session *mm_6n_session_open(int id) {
    mm_6n_Session *s = (mm_6n_Session *)mm_new(sizeof(mm_6n_Session));
    s->id = id;
    s->state = 1;
    return s;
}

int func_mm_6_n(void) {
    mm_6n_Session *s = mm_6n_session_open(21);
    s->state = 2;

    printf("[MAIN] id=%d state=%d\n", s->id, s->state);

    free(s);  /* 不合规 */             /* MISMATCH_S: new 分配却用 free 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_6_y
合规性：合规
用例描述：MISMATCH_S case_006：工厂 new 构造对象、调用方 delete 释放
**************************************************************************************/
typedef struct {
    int id;
    int state;
} mm_6y_Session;

/* 工厂: 使用 new 构造 Session 对象（原 C++ 类构造在此以显式赋值等价表达） */
static mm_6y_Session *mm_6y_session_open(int id) {
    mm_6y_Session *s = (mm_6y_Session *)mm_new(sizeof(mm_6y_Session));
    s->id = id;
    s->state = 1;
    return s;
}

int func_mm_6_y(void) {
    mm_6y_Session *s = mm_6y_session_open(21);
    s->state = 2;

    printf("[MAIN] id=%d state=%d\n", s->id, s->state);

    mm_delete(s);                       /* 修复: new 配对 delete */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_7_n
合规性：不合规
用例描述：MISMATCH_S case_007：条件分支 malloc/calloc 分配却用 delete 释放
**************************************************************************************/
#define mm_7n_SLOTS 12

/* 依据扩容标记申请缓冲区（malloc / calloc 二选一） */
static int *mm_7n_claim_slots(int grow) {
    int *p;

    if (grow) {
        p = (int *)malloc(mm_7n_SLOTS * sizeof(int));   /* malloc 申请 */
    } else {
        p = (int *)calloc(mm_7n_SLOTS, sizeof(int));    /* calloc 申请 */
    }
    return p;
}

int func_mm_7_n(void) {
    static volatile int grow_seed;
    int grow = grow_seed != 0;
    int *p = mm_7n_claim_slots(grow);
    int i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < mm_7n_SLOTS; i++) {
        p[i] = i;
    }

    printf("[MAIN] p0=%d\n", p[0]);

    mm_delete(p);  /* 不合规 */        /* MISMATCH_S: malloc/calloc 分配却用 delete 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_7_y
合规性：合规
用例描述：MISMATCH_S case_007：条件分支 malloc/calloc 分配配对 free 释放
**************************************************************************************/
#define mm_7y_SLOTS 12

/* 依据扩容标记申请缓冲区（malloc / calloc 二选一） */
static int *mm_7y_claim_slots(int grow) {
    int *p;

    if (grow) {
        p = (int *)malloc(mm_7y_SLOTS * sizeof(int));   /* malloc 申请 */
    } else {
        p = (int *)calloc(mm_7y_SLOTS, sizeof(int));    /* calloc 申请 */
    }
    return p;
}

int func_mm_7_y(void) {
    static volatile int grow_seed;
    int grow = grow_seed != 0;
    int *p = mm_7y_claim_slots(grow);
    int i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < mm_7y_SLOTS; i++) {
        p[i] = i;
    }

    printf("[MAIN] p0=%d\n", p[0]);

    free(p);                            /* 修复: malloc/calloc 配对 free */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_8_n
合规性：不合规
用例描述：MISMATCH_S case_008：new[] 分配数组、条件路径用标量 delete 释放
**************************************************************************************/
#define mm_8n_N8 16

/* 计算数组中元素之和 */
static long mm_8n_sum_array(int *arr, int n) {
    long total = 0;
    int i;
    for (i = 0; i < n; i++) {
        total += arr[i];
    }
    return total;
}

int func_mm_8_n(void) {
    int *arr = (int *)mm_new_array(mm_8n_N8 * sizeof(int));   /* new[] 分配数组 */
    int from_cache = 0;
    int i;
    long total;

    for (i = 0; i < mm_8n_N8; i++) {
        arr[i] = i * 3;
    }

    total = mm_8n_sum_array(arr, mm_8n_N8);
    printf("[MAIN] total=%ld\n", total);

    if (!from_cache) {
        mm_delete(arr);  /* 不合规 */  /* MISMATCH_S: new[] 应用 delete[] 释放 */
    }

    return 0;
}

/*************************************************************************************
函数名：func_mm_8_y
合规性：合规
用例描述：MISMATCH_S case_008：new[] 分配数组、条件路径配对 delete[] 释放
**************************************************************************************/
#define mm_8y_N8 16

/* 计算数组中元素之和 */
static long mm_8y_sum_array(int *arr, int n) {
    long total = 0;
    int i;
    for (i = 0; i < n; i++) {
        total += arr[i];
    }
    return total;
}

int func_mm_8_y(void) {
    int *arr = (int *)mm_new_array(mm_8y_N8 * sizeof(int));   /* new[] 分配数组 */
    int from_cache = 0;
    int i;
    long total;

    for (i = 0; i < mm_8y_N8; i++) {
        arr[i] = i * 3;
    }

    total = mm_8y_sum_array(arr, mm_8y_N8);
    printf("[MAIN] total=%ld\n", total);

    if (!from_cache) {
        mm_delete_array(arr);           /* 修复: new[] 配对 delete[] */
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_9_n
合规性：不合规
用例描述：MISMATCH_S case_009：calloc 结构体数组分配却用 delete 释放
**************************************************************************************/
#define mm_9n_COUNT 6

typedef struct {
    int   id;
    float weight;
} mm_9n_Item;

int func_mm_9_n(void) {
    mm_9n_Item *items = (mm_9n_Item *)calloc(mm_9n_COUNT, sizeof(mm_9n_Item));   /* calloc 分配 */
    float sum = 0.0f;
    int i;

    if (items == NULL) {
        return -1;
    }

    for (i = 0; i < mm_9n_COUNT; i++) {
        items[i].id = i;
        items[i].weight = (float)(i + 1) * 1.5f;
        sum += items[i].weight;
    }

    printf("[MAIN] sum=%f\n", (double)sum);

    mm_delete(items);  /* 不合规 */        /* MISMATCH_S: calloc 分配却用 delete 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_9_y
合规性：合规
用例描述：MISMATCH_S case_009：calloc 结构体数组分配配对 free 释放
**************************************************************************************/
#define mm_9y_COUNT 6

typedef struct {
    int   id;
    float weight;
} mm_9y_Item;

int func_mm_9_y(void) {
    mm_9y_Item *items = (mm_9y_Item *)calloc(mm_9y_COUNT, sizeof(mm_9y_Item));   /* calloc 分配 */
    float sum = 0.0f;
    int i;

    if (items == NULL) {
        return -1;
    }

    for (i = 0; i < mm_9y_COUNT; i++) {
        items[i].id = i;
        items[i].weight = (float)(i + 1) * 1.5f;
        sum += items[i].weight;
    }

    printf("[MAIN] sum=%f\n", (double)sum);

    free(items);                        /* 修复: calloc 配对 free */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_10_n
合规性：不合规
用例描述：MISMATCH_S case_010：new 对象经别名与二级指针传递却用 free 释放
**************************************************************************************/
/* data 指向静态池：本样例只考察 new 对象被 free 释放的错配，
 * 内层缓冲不参与分配方式，避免引入额外泄漏检出。 */
static char mm_10n_g_buf_pool[64];

typedef struct {
    int   size;
    char *data;
} mm_10n_Buffer;

/* 工厂：用 new 申请对象，构造语义在此显式赋值 */
static mm_10n_Buffer *mm_10n_buffer_new(int n) {
    mm_10n_Buffer *b = (mm_10n_Buffer *)mm_new(sizeof(mm_10n_Buffer));
    b->size = n;
    b->data = mm_10n_g_buf_pool;
    return b;
}

int func_mm_10_n(void) {
    mm_10n_Buffer *buf = mm_10n_buffer_new(32);       /* new 分配对象 */
    mm_10n_Buffer *alias;
    mm_10n_Buffer **handle;

    buf->data[0] = 'B';
    buf->data[1] = '\0';

    alias = buf;                        /* 别名链 */
    handle = &alias;                    /* 二级指针持有 */

    printf("[MAIN] size=%d c=%c\n", (*handle)->size, (*handle)->data[0]);

    free(*handle);  /* 不合规 */       /* MISMATCH_S: new 分配却用 free 释放 */

    return 0;
}

/*************************************************************************************
函数名：func_mm_10_y
合规性：合规
用例描述：MISMATCH_S case_010：new 对象经别名与二级指针传递配对 delete 释放
**************************************************************************************/
/* data 指向静态池：本样例只考察 new 对象被 free 释放的错配，
 * 内层缓冲不参与分配方式，避免引入额外泄漏检出。 */
static char mm_10y_g_buf_pool[64];

typedef struct {
    int   size;
    char *data;
} mm_10y_Buffer;

/* 工厂：用 new 申请对象，构造语义在此显式赋值 */
static mm_10y_Buffer *mm_10y_buffer_new(int n) {
    mm_10y_Buffer *b = (mm_10y_Buffer *)mm_new(sizeof(mm_10y_Buffer));
    b->size = n;
    b->data = mm_10y_g_buf_pool;
    return b;
}

int func_mm_10_y(void) {
    mm_10y_Buffer *buf = mm_10y_buffer_new(32);       /* new 分配对象 */
    mm_10y_Buffer *alias;
    mm_10y_Buffer **handle;

    buf->data[0] = 'B';
    buf->data[1] = '\0';

    alias = buf;                        /* 别名链 */
    handle = &alias;                    /* 二级指针持有 */

    printf("[MAIN] size=%d c=%c\n", (*handle)->size, (*handle)->data[0]);

    mm_delete(*handle);                 /* 修复: new 配对 delete */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_mm_11_n
合规性：不合规
用例描述：MISMATCH_S case_011：跨文件 10 层调用链末端 new[] 分配、main 用 free 释放
**************************************************************************************/
/* 跨文件 10 层调用链（第 1~5 跳在本文件）：
 *   main -> L1 -> L2 -> L3 -> L4 -> L5 -> helper_entry(第6跳) -> H6 -> H7 -> H8 -> H9(链尾)
 * 链尾 H9 用 new int[] 分配堆数组，指针沿 return 逐层回传到 main，
 * main 却用 free() 释放 -> 申请/释放方式不匹配。 */
int *mm_11n_helper_entry(void);

/* ---------- L5：第 5 跳（被 L4 调用，转调跨文件 helper_entry） ---------- */
static int *mm_11n_L5(void) {
    int tab[4];
    int i;
    int sum = 0;
    for (i = 0; i < 4; i++) {
        tab[i] = i * i;
        sum += tab[i];               /* 数组参与运算，有真实效果 */
    }
    printf("[L5] sum=%d\n", sum);
    return mm_11n_helper_entry();           /* 第 6 跳：跨文件进入 helper */
}

/* ---------- L4：第 4 跳（指针别名 + 条件分支） ---------- */
static int *mm_11n_L4(void) {
    int n = 3;
    int *alias = &n;                 /* 指针别名 */
    if (*alias > 0) {
        printf("[L4] n=%d\n", *alias);
    }
    return mm_11n_L5();
}

/* ---------- L3：第 3 跳（局部数组循环填充） ---------- */
static int *mm_11n_L3(void) {
    int buf[3];
    int i;
    for (i = 0; i < 3; i++) {
        buf[i] = i + 1;
    }
    printf("[L3] buf[2]=%d\n", buf[2]);
    return mm_11n_L4();
}

/* ---------- L2：第 2 跳（循环 + 条件计数） ---------- */
static int *mm_11n_L2(void) {
    int flag = 0;
    int i;
    for (i = 0; i < 5; i++) {
        if (i % 2 == 0) {
            flag++;
        }
    }
    printf("[L2] flag=%d\n", flag);
    return mm_11n_L3();
}

/* ---------- L1：第 1 跳（main 直接调用，指针别名读取） ---------- */
static int *mm_11n_L1(void) {
    int seed = 7;
    int *pp = &seed;                 /* 指针别名 */
    printf("[L1] seed=%d\n", *pp);
    return mm_11n_L2();
}

int func_mm_11_n(void) {
    int data[6];
    int i;
    int *p;

    for (i = 0; i < 6; i++) {
        data[i] = i * 2;
    }
    printf("[MAIN] data[5]=%d\n", data[5]);

    p = mm_11n_L1();                        /* 经 10 跳跨文件链取回 new[] 分配的指针 */
    if (p == NULL) {
        printf("[MAIN] alloc failed\n");
        return 1;
    }

    printf("[MAIN] p[0]=%d\n", p[0]);    /* 先读取，再释放 */

    free(p);  /* 不合规 */             /* MISMATCH_S: new[] 分配却用 free 释放 */
                                        /* free 之后不再解引用 p */

    return 0;
}

/*************************************************************************************
函数名：func_mm_11_y
合规性：合规
用例描述：MISMATCH_S case_011：跨文件 10 层调用链末端 new[] 分配、main 配对 delete[] 释放
**************************************************************************************/
/* 跨文件 10 层调用链（第 1~5 跳在本文件）：链尾 H9 仍用 new int[] 分配、
 * 指针逐层返回，但 main 改用 delete[] 释放，与 new[] 正确配对。 */
int *mm_11y_helper_entry(void);

/* ---------- L5：第 5 跳（被 L4 调用，转调跨文件 helper_entry） ---------- */
static int *mm_11y_L5(void) {
    int tab[4];
    int i;
    int sum = 0;
    for (i = 0; i < 4; i++) {
        tab[i] = i * i;
        sum += tab[i];
    }
    printf("[L5] sum=%d\n", sum);
    return mm_11y_helper_entry();
}

/* ---------- L4：第 4 跳（指针别名 + 条件分支） ---------- */
static int *mm_11y_L4(void) {
    int n = 3;
    int *alias = &n;
    if (*alias > 0) {
        printf("[L4] n=%d\n", *alias);
    }
    return mm_11y_L5();
}

/* ---------- L3：第 3 跳（局部数组循环填充） ---------- */
static int *mm_11y_L3(void) {
    int buf[3];
    int i;
    for (i = 0; i < 3; i++) {
        buf[i] = i + 1;
    }
    printf("[L3] buf[2]=%d\n", buf[2]);
    return mm_11y_L4();
}

/* ---------- L2：第 2 跳（循环 + 条件计数） ---------- */
static int *mm_11y_L2(void) {
    int flag = 0;
    int i;
    for (i = 0; i < 5; i++) {
        if (i % 2 == 0) {
            flag++;
        }
    }
    printf("[L2] flag=%d\n", flag);
    return mm_11y_L3();
}

/* ---------- L1：第 1 跳（main 直接调用，指针别名读取） ---------- */
static int *mm_11y_L1(void) {
    int seed = 7;
    int *pp = &seed;
    printf("[L1] seed=%d\n", *pp);
    return mm_11y_L2();
}

int func_mm_11_y(void) {
    int data[6];
    int i;
    int *p;

    for (i = 0; i < 6; i++) {
        data[i] = i * 2;
    }
    printf("[MAIN] data[5]=%d\n", data[5]);

    p = mm_11y_L1();
    if (p == NULL) {
        printf("[MAIN] alloc failed\n");
        return 1;
    }

    printf("[MAIN] p[0]=%d\n", p[0]);

    mm_delete_array(p);                 /* 修复: new[] 配对 delete[] */

    return 0;	/* 合规 */
}
