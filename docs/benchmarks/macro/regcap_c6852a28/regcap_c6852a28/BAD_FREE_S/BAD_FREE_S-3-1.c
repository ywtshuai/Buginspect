/*************************************************************************************
文件名：bad_free_1.c
规则号：SAGA BAD_FREE_S
规则描述：释放非堆上的内存
级别：——
内容：BAD_FREE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BAD_FREE_S-3-3.h"

/*************************************************************************************
函数名：func_badfree_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
int func_badfree_1_n(void) {
    int  counter = 0;
    int *p = &counter;                  /* p 指向栈上的局部变量 */

    *p = 10;
    printf("[MAIN] counter=%d\n", counter);

    free(p);  /* 不合规 */             /* BAD_FREE_S: 释放栈变量地址 */

    return 0;
}

/*************************************************************************************
函数名：func_badfree_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
int func_badfree_1_y(void) {
    int  counter = 0;
    int *p = &counter;                  /* p 指向栈上的局部变量 */

    *p = 10;
    printf("[MAIN] counter=%d\n", counter);

    /* 修复: p 指向栈变量, 不属于堆, 不得释放 */
    /* free(p); 已移除 */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 全局缓冲区: 静态存储区, 不由 malloc 分配 */
static char badfree_2n_g_buffer[128];

int func_badfree_2_n(void) {
    int i;
    for (i = 0; i < 128; i++) {
        badfree_2n_g_buffer[i] = (char)('a' + (i % 26));
    }

    printf("[MAIN] g_buffer[0]=%c\n", badfree_2n_g_buffer[0]);

    free(badfree_2n_g_buffer);  /* 不合规 */      /* BAD_FREE_S: 释放全局数组地址 */

    return 0;
}

/*************************************************************************************
函数名：func_badfree_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 全局缓冲区: 静态存储区, 不由 malloc 分配 */
static char badfree_2y_g_buffer[128];

int func_badfree_2_y(void) {
    int i;
    for (i = 0; i < 128; i++) {
        badfree_2y_g_buffer[i] = (char)('a' + (i % 26));
    }

    printf("[MAIN] g_buffer[0]=%c\n", badfree_2y_g_buffer[0]);

    /* 修复: g_buffer 是静态存储区数组, 不得释放 */
    /* free(g_buffer); 已移除 */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *name;
} badfree_3n_Node;

int func_badfree_3_n(void) {
    badfree_3n_Node n;                             /* 栈上结构体 */
    n.id = 7;
    n.name = "stack-node";

    badfree_3n_Node *pn = &n;

    printf("[MAIN] node id=%d name=%s\n", pn->id, pn->name);

    free(pn);  /* 不合规 */            /* BAD_FREE_S: 释放栈结构体地址 */

    return 0;
}

/*************************************************************************************
函数名：func_badfree_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *name;
} badfree_3y_Node;

int func_badfree_3_y(void) {
    badfree_3y_Node n;                             /* 栈上结构体 */
    n.id = 7;
    n.name = "stack-node";

    badfree_3y_Node *pn = &n;

    printf("[MAIN] node id=%d name=%s\n", pn->id, pn->name);

    /* 修复: pn 指向栈结构体, 不属于堆, 不得释放 */
    /* free(pn); 已移除 */

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 清理函数: 误把传入地址当作堆内存释放 */
static void badfree_4n_cleanup(void *ptr) {
    free(ptr);                          /* 不合规 */  /* BAD_FREE_S: ptr 指向栈 */
}

int func_badfree_4_n(void) {
    int local_data = 99;

    printf("[MAIN] local_data=%d\n", local_data);

    badfree_4n_cleanup(&local_data);               /* BAD_FREE_S: 传入栈地址并被 free */

    return 0;
}

/*************************************************************************************
函数名：func_badfree_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 清理函数: 只回收堆内存 */
static void badfree_4y_cleanup(void *ptr) {
    free(ptr);                          /* ptr 现为 malloc 得到的堆指针, 释放合法 */
}

int func_badfree_4_y(void) {
    int local_data = 99;
    int *heap_data = (int *)malloc(sizeof(int));    /* 修复: 使用堆内存承载数据 */

    if (heap_data == NULL) {
        return -1;
    }
    *heap_data = local_data;
    printf("[MAIN] local_data=%d\n", local_data);
    printf("[MAIN] heap_data=%d\n", *heap_data);

    badfree_4y_cleanup(heap_data);                 /* 修复: 传入堆指针, free 合法 */
    heap_data = NULL;

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 全局静态缓冲区: 不属于堆 */
static char badfree_5n_g_pool[256];

/* 返回全局缓冲地址(非堆内存) */
static char *badfree_5n_pool_acquire(void) {
    return badfree_5n_g_pool;
}

int func_badfree_5_n(void) {
    char *buf = badfree_5n_pool_acquire();

    buf[0] = 'P';
    buf[1] = '\0';
    printf("[MAIN] buf=%s\n", buf);

    free(buf);  /* 不合规 */           /* BAD_FREE_S: 释放静态区地址 */

    return 0;
}

/*************************************************************************************
函数名：func_badfree_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 返回一块堆内存(而非静态区地址) */
static char *badfree_5y_pool_acquire(void) {
    char *p = (char *)malloc(256);      /* 修复: 改为堆分配, 可合法释放 */
    if (p == NULL) {
        return NULL;
    }
    p[0] = '\0';
    return p;
}

int func_badfree_5_y(void) {
    char *buf = badfree_5y_pool_acquire();

    if (buf == NULL) {
        return -1;
    }
    buf[0] = 'P';
    buf[1] = '\0';
    printf("[MAIN] buf=%s\n", buf);

    free(buf);                          /* 修复: buf 为堆指针, 释放合法 */
    buf = NULL;

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 循环填充缓冲 */
static void badfree_6n_ledger_fill(char *buf, int n) {
    int i;
    for (i = 0; i < n - 1; i++) {
        buf[i] = (char)('a' + (i % 26));
    }
    buf[n - 1] = '\0';
}

/* 台账维护: 静态区缓冲经条件选中后误释放 */
static int badfree_6n_ledger_update(int use_big) {
    static char big[64];                    /* 静态存储区, 不属于堆 */
    static char small[32];
    char *buf;

    if (use_big) {
        buf = big;
        badfree_6n_ledger_fill(buf, 64);
    } else {
        buf = small;
        badfree_6n_ledger_fill(buf, 32);
    }
    printf("[LEDGER] %s\n", buf);

    free(buf);  /* 不合规 */               /* BAD_FREE_S: 释放静态区地址 */
    return 0;
}

int func_badfree_6_n(void) {
    int mode = 1;
    return badfree_6n_ledger_update(mode);
}

/*************************************************************************************
函数名：func_badfree_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 循环填充缓冲 */
static void badfree_6y_ledger_fill(char *buf, int n) {
    int i;
    for (i = 0; i < n - 1; i++) {
        buf[i] = (char)('a' + (i % 26));
    }
    buf[n - 1] = '\0';
}

/* 台账维护: 静态区缓冲经条件选中, 使用后不释放 */
static int badfree_6y_ledger_update(int use_big) {
    static char big[64];                    /* 静态存储区, 不属于堆 */
    static char small[32];
    char *buf;

    if (use_big) {
        buf = big;
        badfree_6y_ledger_fill(buf, 64);
    } else {
        buf = small;
        badfree_6y_ledger_fill(buf, 32);
    }
    printf("[LEDGER] %s\n", buf);

    /* 修复: buf 指向静态存储区, 不得释放 */
    /* free(buf); 已移除 */
    return 0;
}

int func_badfree_6_y(void) {
    int mode = 1;
    return badfree_6y_ledger_update(mode);	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 全局统计表: 静态存储区 */
static int badfree_7n_g_table[16];

/* 辅助函数: 初始化全局表 */
static void badfree_7n_table_init(void) {
    int i;
    for (i = 0; i < 16; i++) {
        badfree_7n_g_table[i] = i * 7;
    }
}

/* 访问器: 返回表中指定元素的地址(非堆内存) */
static int *badfree_7n_table_at(int idx) {
    if (idx < 0 || idx >= 16) {
        return NULL;
    }
    return &badfree_7n_g_table[idx];
}

int func_badfree_7_n(void) {
    int *slot;

    badfree_7n_table_init();

    slot = badfree_7n_table_at(5);
    if (slot == NULL) {
        printf("[MAIN] invalid index\n");
        return 1;
    }
    printf("[MAIN] slot=%d\n", *slot);

    free(slot);  /* 不合规 */              /* BAD_FREE_S: 释放全局数组元素地址 */
    return 0;
}

/*************************************************************************************
函数名：func_badfree_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 全局统计表: 静态存储区 */
static int badfree_7y_g_table[16];

/* 辅助函数: 初始化全局表 */
static void badfree_7y_table_init(void) {
    int i;
    for (i = 0; i < 16; i++) {
        badfree_7y_g_table[i] = i * 7;
    }
}

/* 访问器: 返回表中指定元素的地址(非堆内存) */
static int *badfree_7y_table_at(int idx) {
    if (idx < 0 || idx >= 16) {
        return NULL;
    }
    return &badfree_7y_g_table[idx];
}

int func_badfree_7_y(void) {
    int *slot;

    badfree_7y_table_init();

    slot = badfree_7y_table_at(5);
    if (slot == NULL) {
        printf("[MAIN] invalid index\n");
        return 1;
    }
    printf("[MAIN] slot=%d\n", *slot);

    /* 修复: slot 指向全局数组元素, 不得释放 */
    /* free(slot); 已移除 */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
int func_badfree_8_n(void) {
    int   acc = 0;                          /* 栈上标量累加器 */
    int  *holder;
    int **indirect;
    int   limit;
    int   i;

    if (scanf("%d", &limit) != 1) {
        return 1;
    }
    for (i = 1; i <= limit; i++) {
        acc += i * 3;
    }
    if (acc <= 0) {
        printf("[MAIN] empty accumulator\n");
        return 1;
    }
    printf("[MAIN] acc=%d\n", acc);

    holder   = &acc;                        /* 指向栈上标量 */
    indirect = &holder;                     /* 二级指针间接持有该地址 */
    printf("[MAIN] indirect=%d\n", **indirect);

    free(holder);  /* 不合规 */            /* BAD_FREE_S: 释放栈变量地址 */
    return 0;
}

/*************************************************************************************
函数名：func_badfree_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
int func_badfree_8_y(void) {
    int   acc = 0;                          /* 栈上标量累加器 */
    int  *holder;
    int **indirect;
    int   limit;
    int   i;

    if (scanf("%d", &limit) != 1) {
        return 1;
    }
    for (i = 1; i <= limit; i++) {
        acc += i * 3;
    }
    if (acc <= 0) {
        printf("[MAIN] empty accumulator\n");
        return 1;
    }
    printf("[MAIN] acc=%d\n", acc);

    holder   = &acc;                        /* 指向栈上标量 */
    indirect = &holder;                     /* 二级指针间接持有该地址 */
    printf("[MAIN] indirect=%d\n", **indirect);

    /* 修复: holder 指向栈变量, 不得释放 */
    /* free(holder); 已移除 */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 求数组元素之和 */
static int badfree_9n_win_sum(const int *p, int n) {
    int i;
    int acc = 0;
    for (i = 0; i < n; i++) {
        acc += p[i];
    }
    return acc;
}

int func_badfree_9_n(void) {
    int  win[10];                           /* 栈数组 */
    int  total;
    int  idx;
    int  i;

    if (scanf("%d", &idx) != 1) {
        return 1;
    }
    if (idx < 0 || idx > 9) {
        idx = 0;
    }
    for (i = 0; i < 10; i++) {
        win[i] = i * i;
    }
    total = badfree_9n_win_sum(win, 10);
    if (total <= 0) {
        printf("[MAIN] empty window\n");
        return 1;
    }
    printf("[MAIN] total=%d\n", total);

    int *sel = &win[idx];                   /* 指向栈数组元素 */
    printf("[MAIN] sel=%d\n", *sel);

    free(sel);  /* 不合规 */               /* BAD_FREE_S: 释放栈数组元素地址 */
    return 0;
}

/*************************************************************************************
函数名：func_badfree_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 求数组元素之和 */
static int badfree_9y_win_sum(const int *p, int n) {
    int i;
    int acc = 0;
    for (i = 0; i < n; i++) {
        acc += p[i];
    }
    return acc;
}

int func_badfree_9_y(void) {
    int  win[10];                           /* 栈数组 */
    int  total;
    int  idx;
    int  i;

    if (scanf("%d", &idx) != 1) {
        return 1;
    }
    if (idx < 0 || idx > 9) {
        idx = 0;
    }
    for (i = 0; i < 10; i++) {
        win[i] = i * i;
    }
    total = badfree_9y_win_sum(win, 10);
    if (total <= 0) {
        printf("[MAIN] empty window\n");
        return 1;
    }
    printf("[MAIN] total=%d\n", total);

    int *sel = &win[idx];                   /* 指向栈数组元素 */
    printf("[MAIN] sel=%d\n", *sel);

    /* 修复: sel 指向栈数组元素, 不得释放 */
    /* free(sel); 已移除 */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   hits;
    int   misses;
    int   total;
} badfree_10n_Stats;

/* 全局统计实例: 静态存储区 */
static badfree_10n_Stats badfree_10n_g_stats;

/* 辅助函数: 合并两次统计结果 */
static void badfree_10n_stats_merge(int hits, int misses) {
    badfree_10n_g_stats.hits += hits;
    badfree_10n_g_stats.misses += misses;
    badfree_10n_g_stats.total = badfree_10n_g_stats.hits + badfree_10n_g_stats.misses;
}

int func_badfree_10_n(void) {
    int *counter;
    int  i;

    badfree_10n_g_stats.hits = 0;
    badfree_10n_g_stats.misses = 0;
    badfree_10n_g_stats.total = 0;

    for (i = 0; i < 5; i++) {
        badfree_10n_stats_merge(i + 1, i);
    }
    printf("[MAIN] total=%d\n", badfree_10n_g_stats.total);

    if (badfree_10n_g_stats.total > 0) {
        counter = &badfree_10n_g_stats.hits;            /* 指向全局结构体成员 */
    } else {
        counter = &badfree_10n_g_stats.misses;
    }
    printf("[MAIN] counter=%d\n", *counter);

    free(counter);  /* 不合规 */           /* BAD_FREE_S: 释放全局结构体成员地址 */
    return 0;
}

/*************************************************************************************
函数名：func_badfree_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   hits;
    int   misses;
    int   total;
} badfree_10y_Stats;

/* 全局统计实例: 静态存储区 */
static badfree_10y_Stats badfree_10y_g_stats;

/* 辅助函数: 合并两次统计结果 */
static void badfree_10y_stats_merge(int hits, int misses) {
    badfree_10y_g_stats.hits += hits;
    badfree_10y_g_stats.misses += misses;
    badfree_10y_g_stats.total = badfree_10y_g_stats.hits + badfree_10y_g_stats.misses;
}

int func_badfree_10_y(void) {
    int *counter;
    int  i;

    badfree_10y_g_stats.hits = 0;
    badfree_10y_g_stats.misses = 0;
    badfree_10y_g_stats.total = 0;

    for (i = 0; i < 5; i++) {
        badfree_10y_stats_merge(i + 1, i);
    }
    printf("[MAIN] total=%d\n", badfree_10y_g_stats.total);

    if (badfree_10y_g_stats.total > 0) {
        counter = &badfree_10y_g_stats.hits;            /* 指向全局结构体成员 */
    } else {
        counter = &badfree_10y_g_stats.misses;
    }
    printf("[MAIN] counter=%d\n", *counter);

    /* 修复: counter 指向全局结构体成员, 不得释放 */
    /* free(counter); 已移除 */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_badfree_11_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* ===== 第 5 跳 L5: 循环聚合噪音 ===== */
static void badfree_11n_L5(void) {
    int i;
    int acc = 0;

    for (i = 1; i <= 3; i++) {
        acc += i;
    }
    printf("[L5] acc=%d\n", acc);
    badfree_11n_helper_entry();
}

/* ===== 第 4 跳 L4: 局部数组填充 ===== */
static void badfree_11n_L4(void) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = (i + 1) * 6;
    }
    printf("[L4] tmp[2]=%d\n", tmp[2]);
    badfree_11n_L5();
}

/* ===== 第 3 跳 L3: 指针别名噪音 ===== */
static void badfree_11n_L3(void) {
    int seed = 11;
    int *alias = &seed;

    printf("[L3] seed=%d\n", *alias);
    badfree_11n_L4();
}

/* ===== 第 2 跳 L2: 循环累加噪音 ===== */
static void badfree_11n_L2(void) {
    int i;
    int acc = 0;

    for (i = 0; i < 2; i++) {
        acc += i * 9;
    }
    printf("[L2] acc=%d\n", acc);
    badfree_11n_L3();
}

/* ===== 第 1 跳 L1: 入口编排 ===== */
static void badfree_11n_L1(void) {
    printf("[L1] start validation task\n");
    badfree_11n_L2();
}

int func_badfree_11_n(void) {
    printf("[MAIN] start 10-hop cross-file chain\n");

    /* 校验任务沿 10 跳链下传, 链尾在栈地址上错误调用 free */
    badfree_11n_L1();

    printf("[MAIN] done\n");
    return 0;
}

/*************************************************************************************
函数名：func_badfree_11_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* ===== 第 5 跳 L5: 循环聚合噪音 ===== */
static void badfree_11y_L5(void) {
    int i;
    int acc = 0;

    for (i = 1; i <= 3; i++) {
        acc += i;
    }
    printf("[L5] acc=%d\n", acc);
    badfree_11y_helper_entry();
}

/* ===== 第 4 跳 L4: 局部数组填充 ===== */
static void badfree_11y_L4(void) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = (i + 1) * 6;
    }
    printf("[L4] tmp[2]=%d\n", tmp[2]);
    badfree_11y_L5();
}

/* ===== 第 3 跳 L3: 指针别名噪音 ===== */
static void badfree_11y_L3(void) {
    int seed = 11;
    int *alias = &seed;

    printf("[L3] seed=%d\n", *alias);
    badfree_11y_L4();
}

/* ===== 第 2 跳 L2: 循环累加噪音 ===== */
static void badfree_11y_L2(void) {
    int i;
    int acc = 0;

    for (i = 0; i < 2; i++) {
        acc += i * 9;
    }
    printf("[L2] acc=%d\n", acc);
    badfree_11y_L3();
}

/* ===== 第 1 跳 L1: 入口编排 ===== */
static void badfree_11y_L1(void) {
    printf("[L1] start validation task\n");
    badfree_11y_L2();
}

int func_badfree_11_y(void) {
    printf("[MAIN] start 10-hop cross-file chain\n");

    badfree_11y_L1();

    printf("[MAIN] done\n");
    return 0;	/* 合规 */
}
