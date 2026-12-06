/*************************************************************************************
文件名：use_after_free_1.c
规则号：SAGA USE_AFTER_FREE_S
规则描述：释放后使用
级别：——
内容：USE_AFTER_FREE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "USE_AFTER_FREE_S-3-3.h"

/*************************************************************************************
函数名：func_uaf_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int id;
    int value;
} uaf_1n_Config;

int func_uaf_1_n(void) {
    uaf_1n_Config *cfg = (uaf_1n_Config *)malloc(sizeof(uaf_1n_Config));
    if (cfg == NULL) {
        return -1;
    }

    cfg->id = 1;
    cfg->value = 100;

    free(cfg);                          /* FREE 点: 释放 cfg */

    cfg->value = 200;  /* 不合规 */    /* USE_AFTER_FREE_S: 通过原指针 cfg 写入 */

    return 0;
}

/*************************************************************************************
函数名：func_uaf_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int id;
    int value;
} uaf_1y_Config;

int func_uaf_1_y(void) {
    uaf_1y_Config *cfg = (uaf_1y_Config *)malloc(sizeof(uaf_1y_Config));
    if (cfg == NULL) {
        return -1;
    }

    cfg->id = 1;
    cfg->value = 100;
    printf("[MAIN] id=%d value=%d\n", cfg->id, cfg->value);

    free(cfg);                          /* FREE 点: 释放 cfg */
    cfg = NULL;                         /* 修复: 释放后立即置空 */

    if (cfg != NULL) {                  /* 修复: 使用前判空 */
        cfg->value = 200;
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   code;
    char *tag;
} uaf_2n_Record;

int func_uaf_2_n(void) {
    uaf_2n_Record *orig = (uaf_2n_Record *)malloc(sizeof(uaf_2n_Record));
    if (orig == NULL) {
        return -1;
    }
    orig->code = 7;
    orig->tag = (char *)malloc(16);
    if (orig->tag == NULL) {
        free(orig);
        return -1;
    }
    orig->tag[0] = 'A';
    orig->tag[1] = '\0';

    uaf_2n_Record *alias = orig;               /* 建立别名 */

    free(orig->tag);
    free(orig);                         /* FREE 点: 释放 orig(即 alias 指向对象) */

    alias->code = 99;  /* 不合规 */    /* USE_AFTER_FREE_S: 通过别名 alias 写入 */

    return 0;
}

/*************************************************************************************
函数名：func_uaf_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   code;
    char *tag;
} uaf_2y_Record;

int func_uaf_2_y(void) {
    uaf_2y_Record *orig = (uaf_2y_Record *)malloc(sizeof(uaf_2y_Record));
    if (orig == NULL) {
        return -1;
    }
    orig->code = 7;
    orig->tag = (char *)malloc(16);
    if (orig->tag == NULL) {
        free(orig);
        return -1;
    }
    orig->tag[0] = 'A';
    orig->tag[1] = '\0';

    uaf_2y_Record *alias = orig;               /* 建立别名 */

    free(orig->tag);
    orig->tag = NULL;
    free(orig);                         /* FREE 点: 释放 orig */
    orig = NULL;                        /* 修复: 置空 orig */
    alias = NULL;                       /* 修复: 同步置空别名 alias */

    if (alias != NULL) {                /* 修复: 使用前判空 */
        alias->code = 99;
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   index;
    float ratio;
} uaf_3n_Metric;

/* 下游函数: 通过传入的指针写入数据 */
static void uaf_3n_metric_update(uaf_3n_Metric *m, float r) {
    m->ratio = r;                       /* USE_AFTER_FREE_S sink: m 已悬垂 */
}

int func_uaf_3_n(void) {
    uaf_3n_Metric *m = (uaf_3n_Metric *)malloc(sizeof(uaf_3n_Metric));
    if (m == NULL) {
        return -1;
    }
    m->index = 3;
    m->ratio = 1.0f;

    free(m);                            /* FREE 点 */

    uaf_3n_metric_update(m, 2.5f);  /* 不合规 */  /* USE_AFTER_FREE_S: 悬垂指针传入并写入 */

    return 0;
}

/*************************************************************************************
函数名：func_uaf_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   index;
    float ratio;
} uaf_3y_Metric;

/* 下游函数: 通过传入的指针写入数据 */
static void uaf_3y_metric_update(uaf_3y_Metric *m, float r) {
    if (m == NULL) {                    /* 修复: 防御性判空 */
        return;
    }
    m->ratio = r;
}

int func_uaf_3_y(void) {
    uaf_3y_Metric *m = (uaf_3y_Metric *)malloc(sizeof(uaf_3y_Metric));
    if (m == NULL) {
        return -1;
    }
    m->index = 3;
    m->ratio = 1.0f;

    free(m);                            /* FREE 点 */
    m = NULL;                           /* 修复: 释放后立即置空 */

    if (m != NULL) {                    /* 修复: 使用前判空 */
        uaf_3y_metric_update(m, 2.5f);
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
int func_uaf_4_n(void) {
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL) {
        return -1;
    }
    int *q = (int *)malloc(sizeof(int));
    if (q == NULL) {
        free(p);
        return -1;
    }
    *p = 10;
    *q = 20;

    if (*p < *q) {                      /* 恒真: 10 < 20 */
        free(p);                        /* FREE 点: p 被释放 */
        free(q);                        /* q 同时释放, 避免泄漏 */
    } else {
        free(q);                        /* 不可达 */
        free(p);
    }

    *p = 999;  /* 不合规 */            /* USE_AFTER_FREE_S: p 已释放 */

    return 0;
}

/*************************************************************************************
函数名：func_uaf_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
int func_uaf_4_y(void) {
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL) {
        return -1;
    }
    int *q = (int *)malloc(sizeof(int));
    if (q == NULL) {
        free(p);
        return -1;
    }
    *p = 10;
    *q = 20;

    if (*p < *q) {                      /* 恒真: 10 < 20 */
        free(p);                        /* FREE 点: p 被释放 */
        p = NULL;                       /* 修复: 释放后置空 */
        free(q);                        /* q 同时释放, 避免泄漏 */
        q = NULL;
    } else {
        free(q);                        /* 不可达 */
        q = NULL;
        free(p);
        p = NULL;
    }

    if (p != NULL) {                    /* 修复: 使用前判空 */
        *p = 999;
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *name;
} uaf_5n_User;

/* 辅助函数: 向 name 缓冲首字节写入标记 */
static void uaf_5n_user_mark(uaf_5n_User *u, char c) {
    u->name[0] = c;                                 /* 不合规 */  /* USE_AFTER_FREE_S */
}

int func_uaf_5_n(void) {
    uaf_5n_User *u = (uaf_5n_User *)malloc(sizeof(uaf_5n_User));
    if (u == NULL) {
        return -1;
    }
    u->id = 42;
    u->name = (char *)malloc(32);
    if (u->name == NULL) {
        free(u);
        return -1;
    }
    strcpy(u->name, "device");

    free(u->name);                      /* FREE 点: 释放 name 缓冲 */

    /* BUG: name 已释放, 仍传入辅助函数解引用 */
    uaf_5n_user_mark(u, 'X');                  /* USE_AFTER_FREE_S: u->name 已释放 */

    free(u);
    return 0;
}

/*************************************************************************************
函数名：func_uaf_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *name;
} uaf_5y_User;

/* 辅助函数: 向 name 缓冲首字节写入标记 */
static void uaf_5y_user_mark(uaf_5y_User *u, char c) {
    if (u == NULL || u->name == NULL) { /* 修复: 判空后再解引用 */
        return;
    }
    u->name[0] = c;
}

int func_uaf_5_y(void) {
    uaf_5y_User *u = (uaf_5y_User *)malloc(sizeof(uaf_5y_User));
    if (u == NULL) {
        return -1;
    }
    u->id = 42;
    u->name = (char *)malloc(32);
    if (u->name == NULL) {
        free(u);
        return -1;
    }
    strcpy(u->name, "device");
    uaf_5y_user_mark(u, 'Y');                  /* 释放前正常使用 */

    free(u->name);                      /* FREE 点: 释放 name 缓冲 */
    u->name = NULL;                     /* 修复: 释放后置空成员 */

    uaf_5y_user_mark(u, 'X');                  /* 修复: name 为 NULL, 辅助函数直接返回 */

    free(u);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *name;
    int   len;
} uaf_6n_Profile;

/* 二级辅助: 读取缓冲首字节 */
static char uaf_6n_profile_head(const char *p) {
    return p[0];                            /* UAF sink: p 已悬垂 */
}

/* 一级辅助: 求缓冲与标记的拼接长度(间接调用 profile_head) */
static int uaf_6n_profile_tag_len(const char *p, int len) {
    int n = 0;
    for (n = 0; n < len - 1 && p[n] != '\0'; n++) {
        /* 统计可打印字符 */
    }
    return n + (int)uaf_6n_profile_head(p);
}

int func_uaf_6_n(void) {
    uaf_6n_Profile *pr = (uaf_6n_Profile *)malloc(sizeof(uaf_6n_Profile));
    if (pr == NULL) {
        return -1;
    }
    pr->id = 7;
    pr->len = 32;
    pr->name = (char *)malloc(32);
    if (pr->name == NULL) {
        free(pr);
        return -1;
    }
    {
        int i;
        for (i = 0; i < 31; i++) {
            pr->name[i] = (char)('a' + (i % 26));
        }
        pr->name[31] = '\0';
    }

    free(pr->name);                         /* FREE 点: 释放 name 缓冲 */

    /* BUG: name 已释放, 仍经辅助函数读取 */
    printf("[MAIN] taglen=%d\n", uaf_6n_profile_tag_len(pr->name, pr->len));  /* 不合规 */  /* USE_AFTER_FREE_S: pr->name 已释放 */

    free(pr);
    return 0;
}

/*************************************************************************************
函数名：func_uaf_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *name;
    int   len;
} uaf_6y_Profile;

/* 二级辅助: 读取缓冲首字节 */
static char uaf_6y_profile_head(const char *p) {
    if (p == NULL) {                    /* 修复: 判空 */
        return '\0';
    }
    return p[0];
}

/* 一级辅助: 求缓冲与标记的拼接长度(间接调用 profile_head) */
static int uaf_6y_profile_tag_len(const char *p, int len) {
    int n = 0;
    if (p == NULL) {                    /* 修复: 判空 */
        return 0;
    }
    for (n = 0; n < len - 1 && p[n] != '\0'; n++) {
        /* 统计可打印字符 */
    }
    return n + (int)uaf_6y_profile_head(p);
}

int func_uaf_6_y(void) {
    uaf_6y_Profile *pr = (uaf_6y_Profile *)malloc(sizeof(uaf_6y_Profile));
    if (pr == NULL) {
        return -1;
    }
    pr->id = 7;
    pr->len = 32;
    pr->name = (char *)malloc(32);
    if (pr->name == NULL) {
        free(pr);
        return -1;
    }
    {
        int i;
        for (i = 0; i < 31; i++) {
            pr->name[i] = (char)('a' + (i % 26));
        }
        pr->name[31] = '\0';
    }

    printf("[MAIN] taglen=%d\n", uaf_6y_profile_tag_len(pr->name, pr->len));

    free(pr->name);                     /* FREE 点: 释放 name 缓冲 */
    pr->name = NULL;                    /* 修复: 释放后置空成员 */

    free(pr);
    pr = NULL;
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 计算数组中若干元素之和 */
static int uaf_7n_sum_window(const int *p, int n) {
    int i;
    int acc = 0;
    for (i = 0; i < n; i++) {
        acc += p[i];
    }
    return acc;
}

int func_uaf_7_n(void) {
    int n = 8;
    int *values = (int *)malloc((size_t)n * sizeof(int));
    int  i;

    if (values == NULL) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        values[i] = i * 3;
    }
    printf("[MAIN] sum=%d\n", uaf_7n_sum_window(values, n));

    free(values);                           /* FREE 点: 释放 values */

    {
        int total = 0;
        /* BUG: values 已释放, 循环内每轮仍解引用 */
        for (i = 0; i < n; i++) {
            total += values[i];             /* 不合规 */  /* USE_AFTER_FREE_S: values 已释放 */
        }
        printf("[MAIN] total=%d\n", total);
    }
    return 0;
}

/*************************************************************************************
函数名：func_uaf_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 计算数组中若干元素之和 */
static int uaf_7y_sum_window(const int *p, int n) {
    int i;
    int acc = 0;
    for (i = 0; i < n; i++) {
        acc += p[i];
    }
    return acc;
}

int func_uaf_7_y(void) {
    int n = 8;
    int *values = (int *)malloc((size_t)n * sizeof(int));
    int  i;

    if (values == NULL) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        values[i] = i * 3;
    }
    printf("[MAIN] sum=%d\n", uaf_7y_sum_window(values, n));

    {
        int total = 0;
        for (i = 0; i < n; i++) {
            total += values[i];         /* 修复: 释放前完成解引用 */
        }
        printf("[MAIN] total=%d\n", total);
    }

    free(values);                       /* 修复: 使用完毕后再释放 */
    values = NULL;
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   seq;
    char  tag[24];
    int   flags;
} uaf_8n_Task;

/* 辅助函数: 按递增字母填充 tag */
static void uaf_8n_task_fill(uaf_8n_Task *t) {
    int i;
    for (i = 0; i < 23; i++) {
        t->tag[i] = (char)('A' + (i % 26));
    }
    t->tag[23] = '\0';
}

/* 处理: 按 mode 决定是否在分支内释放对象, 合并点仍写入成员 */
static int uaf_8n_task_process(int mode) {
    uaf_8n_Task *t = (uaf_8n_Task *)malloc(sizeof(uaf_8n_Task));

    if (t == NULL) {
        return -1;
    }
    t->seq = 1;
    t->flags = 0;
    uaf_8n_task_fill(t);
    printf("[PROC] tag=%s\n", t->tag);

    if (mode == 1) {
        free(t);                            /* FREE 点: mode==1 时释放 t */
    } else {
        t->flags = 2;                       /* 互补分支: 不释放 */
    }

    /* BUG: mode==1 时 t 已释放, 合并点仍写入成员 */
    t->seq = 99;  /* 不合规 */             /* USE_AFTER_FREE_S: t 已释放 */

    if (mode != 1) {
        free(t);                            /* 仅未释放路径回收 */
    }
    return 0;
}

int func_uaf_8_n(void) {
    int mode = 0;

    if (scanf("%d", &mode) != 1) {
        mode = 1;
    }
    printf("[MAIN] mode=%d\n", mode);

    return uaf_8n_task_process(mode);
}

/*************************************************************************************
函数名：func_uaf_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   seq;
    char  tag[24];
    int   flags;
} uaf_8y_Task;

/* 辅助函数: 按递增字母填充 tag */
static void uaf_8y_task_fill(uaf_8y_Task *t) {
    int i;
    for (i = 0; i < 23; i++) {
        t->tag[i] = (char)('A' + (i % 26));
    }
    t->tag[23] = '\0';
}

/* 处理: mode 决定 flags 取值, 但对象统一在最后释放一次 */
static int uaf_8y_task_process(int mode) {
    uaf_8y_Task *t = (uaf_8y_Task *)malloc(sizeof(uaf_8y_Task));

    if (t == NULL) {
        return -1;
    }
    t->seq = 1;
    t->flags = 0;
    uaf_8y_task_fill(t);
    printf("[PROC] tag=%s\n", t->tag);

    if (mode != 1) {
        t->flags = 2;                   /* 互补分支: 仅改标志, 不释放 */
    }

    t->seq = 99;                        /* 修复: t 仍有效, 写入安全 */

    free(t);                            /* 修复: 统一释放一次 */
    t = NULL;
    return 0;
}

int func_uaf_8_y(void) {
    int mode = 0;

    if (scanf("%d", &mode) != 1) {
        mode = 1;
    }
    printf("[MAIN] mode=%d\n", mode);

    return uaf_8y_task_process(mode);	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   code;
    float weight;
} uaf_9n_Reading;

/* 第三层: 对已释放的 Reading 解引用读取 code */
static int uaf_9n_reading_code(const uaf_9n_Reading *r) {
    return r->code;                         /* UAF sink: r 已悬垂 */
}

/* 第二层: 计算加权值(间接调用 reading_code) */
static float uaf_9n_reading_apply(const uaf_9n_Reading *r, float factor) {
    int   c = uaf_9n_reading_code(r);
    float w = r->weight;
    return (float)c * w * factor;
}

int func_uaf_9_n(void) {
    uaf_9n_Reading *rd = (uaf_9n_Reading *)malloc(sizeof(uaf_9n_Reading));
    float    score;

    if (rd == NULL) {
        return -1;
    }
    rd->code = 12;
    rd->weight = 1.5f;

    free(rd);                               /* FREE 点: 释放 rd */

    /* BUG: rd 已释放, 仍经两级调用链传下去并解引用 */
    score = uaf_9n_reading_apply(rd, 2.0f);        /* 不合规 */  /* USE_AFTER_FREE_S: rd 已释放 */

    if (score > 0.0f) {
        printf("[MAIN] score=%.2f\n", score);
    }
    return 0;
}

/*************************************************************************************
函数名：func_uaf_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   code;
    float weight;
} uaf_9y_Reading;

/* 第三层: 对 Reading 解引用读取 code */
static int uaf_9y_reading_code(const uaf_9y_Reading *r) {
    if (r == NULL) {                    /* 修复: 判空 */
        return 0;
    }
    return r->code;
}

/* 第二层: 计算加权值(间接调用 reading_code) */
static float uaf_9y_reading_apply(const uaf_9y_Reading *r, float factor) {
    if (r == NULL) {                    /* 修复: 判空 */
        return 0.0f;
    }
    int   c = uaf_9y_reading_code(r);
    float w = r->weight;
    return (float)c * w * factor;
}

int func_uaf_9_y(void) {
    uaf_9y_Reading *rd = (uaf_9y_Reading *)malloc(sizeof(uaf_9y_Reading));
    float    score;

    if (rd == NULL) {
        return -1;
    }
    rd->code = 12;
    rd->weight = 1.5f;

    score = uaf_9y_reading_apply(rd, 2.0f);    /* 修复: 释放前完成使用 */

    free(rd);                           /* FREE 点: 释放 rd */
    rd = NULL;                          /* 修复: 释放后置空 */

    if (rd != NULL) {                   /* 修复: 使用前判空 */
        score += uaf_9y_reading_apply(rd, 1.0f);
    }

    if (score > 0.0f) {
        printf("[MAIN] score=%.2f\n", score);
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    int   value;
} uaf_10n_Sample;

typedef struct {
    uaf_10n_Sample *ref;                            /* 保存外部对象引用 */
    int     ready;
} uaf_10n_Slot;

int func_uaf_10_n(void) {
    uaf_10n_Sample *owner = (uaf_10n_Sample *)malloc(sizeof(uaf_10n_Sample));
    uaf_10n_Sample *alias;
    uaf_10n_Slot    slot;
    int     ok;

    if (owner == NULL) {
        return -1;
    }
    owner->id = 3;
    owner->value = 120;

    alias = owner;                          /* 建立别名 */
    slot.ref = alias;                       /* 别名写入结构体字段 */
    slot.ready = 0;
    ok = (owner->id == 3);                  /* 释放前使用, 计算校验标记 */

    free(owner);                            /* FREE 点: 释放 owner(即 alias/slot.ref 指向对象) */

    /* BUG: slot.ref 已释放, 经字段别名写入 */
    slot.ref->value = 999;  /* 不合规 */   /* USE_AFTER_FREE_S: slot.ref 已释放 */

    if (ok) {
        slot.ready = 1;
    }
    printf("[MAIN] ready=%d\n", slot.ready);

    return 0;
}

/*************************************************************************************
函数名：func_uaf_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    int   value;
} uaf_10y_Sample;

typedef struct {
    uaf_10y_Sample *ref;                            /* 保存外部对象引用 */
    int     ready;
} uaf_10y_Slot;

int func_uaf_10_y(void) {
    uaf_10y_Sample *owner = (uaf_10y_Sample *)malloc(sizeof(uaf_10y_Sample));
    uaf_10y_Sample *alias;
    uaf_10y_Slot    slot;
    int     ok;

    if (owner == NULL) {
        return -1;
    }
    owner->id = 3;
    owner->value = 120;

    alias = owner;                          /* 建立别名 */
    slot.ref = alias;                       /* 别名写入结构体字段 */
    slot.ready = 0;
    ok = (owner->id == 3);                  /* 释放前使用, 计算校验标记 */

    free(owner);                            /* FREE 点: 释放 owner */
    owner = NULL;                           /* 修复: 置空 owner */
    alias = NULL;                           /* 修复: 置空别名 */
    slot.ref = NULL;                        /* 修复: 置空字段别名 */

    if (slot.ref != NULL) {                 /* 修复: 使用前判空 */
        slot.ref->value = 999;
    }

    if (ok) {
        slot.ready = 1;
    }
    printf("[MAIN] ready=%d\n", slot.ready);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_11_n
合规性：不合规
用例描述：case_011: 跨文件释放后使用 (USE_AFTER_FREE) —— free 在 helper, 解引用在 main
**************************************************************************************/
/* main 内包装: 申请堆内存, 归一化返回值 */
static int *uaf_11n_alloc_slot(int init) {
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL) {
        return NULL;
    }
    *p = init;
    return p;
}

int func_uaf_11_n(void) {
    int *p = uaf_11n_alloc_slot(5);
    if (p == NULL) {
        printf("[case_011] 分配失败\n");
        return 1;
    }

    /* 别名指针, 增加追踪难度 */
    int *alias = p;

    printf("[case_011] 释放前 *p=%d\n", *alias);

    /* 跨文件释放: free 在 helper_bad.c 内执行 */
    uaf_11n_release_buffer(p);

    /* ==== SINK: 悬垂指针解引用 ==== */
    *alias = 7;  /* 不合规 */  /* USE_AFTER_FREE_S: helper 内已 free */
    /* ==== END SINK ==== */

    /* 释放后写入已完成, 返回状态码, 不再触碰指针 */
    return 0;
}

/*************************************************************************************
函数名：func_uaf_11_y
合规性：合规
用例描述：case_011 合规样例: 跨文件释放后不再使用
**************************************************************************************/
/* main 内包装: 申请堆内存, 归一化返回值 */
static int *uaf_11y_alloc_slot(int init) {
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL) {
        return NULL;
    }
    *p = init;
    return p;
}

int func_uaf_11_y(void) {
    int *p = uaf_11y_alloc_slot(5);
    if (p == NULL) {
        printf("[case_011] 分配失败\n");
        return 1;
    }

    printf("[case_011] 释放前 *p=%d\n", *p);

    /* 合规: helper 释放后已把 p 置 NULL */
    uaf_11y_release_buffer(&p);

    /* 释放后仅判空, 不解引用 */
    if (p == NULL) {
        printf("[case_011] 指针已被释放并置空\n");
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_uaf_12_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define uaf_12n_SLOT_COUNT 4

/* ===== 第 5 跳 L5: 循环聚合噪音; 指针已失效, 原样下传不解引用 ===== */
static void uaf_12n_L5(int *p) {
    int i;
    int acc = 0;

    for (i = 1; i <= 3; i++) {
        acc += i;
    }
    printf("[L5] acc=%d\n", acc);
    uaf_12n_helper_entry(p);
}

/* ===== 第 4 跳 L4: 局部数组填充, 不触碰 p ===== */
static void uaf_12n_L4(int *p) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i + 1;
    }
    printf("[L4] tmp[2]=%d\n", tmp[2]);
    uaf_12n_L5(p);
}

/* ===== 第 3 跳 L3: 指针别名转发 ===== */
static void uaf_12n_L3(int *p) {
    int *alias = p;

    printf("[L3] forwarding dangling pointer\n");
    uaf_12n_L4(alias);
}

/* ===== 第 2 跳 L2: 循环累加噪音 ===== */
static void uaf_12n_L2(int *p) {
    int i;
    int acc = 0;

    for (i = 0; i < 2; i++) {
        acc += i * 5;
    }
    printf("[L2] acc=%d\n", acc);
    uaf_12n_L3(p);
}

/* ===== 第 1 跳 L1: 入口编排 + 空指针保护 ===== */
static void uaf_12n_L1(int *p) {
    if (p == NULL) {
        printf("[L1] null pointer, stop\n");
        return;
    }
    uaf_12n_L2(p);
}

int func_uaf_12_n(void) {
    printf("[MAIN] start 10-hop cross-file chain\n");

    int *slot = (int *)malloc(sizeof(int) * uaf_12n_SLOT_COUNT);
    if (slot == NULL) {
        printf("[MAIN] alloc failed\n");
        return 1;
    }
    int i;
    for (i = 0; i < uaf_12n_SLOT_COUNT; i++) {
        slot[i] = i;
    }
    printf("[MAIN] before free slot[0]=%d\n", slot[0]);

    /* 释放堆内存 */
    free(slot);

    /* BUG: 释放后仍把悬垂指针经 10 跳链下传, 链尾 H9 解引用写入 */
    uaf_12n_L1(slot);  /* 不合规 */   /* USE_AFTER_FREE_S: slot 已 free, 仍下传使用 */

    return 0;
}

/*************************************************************************************
函数名：func_uaf_12_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define uaf_12y_SLOT_COUNT 4

/* ===== 第 5 跳 L5: 循环聚合噪音 ===== */
static void uaf_12y_L5(int *p) {
    int i;
    int acc = 0;

    for (i = 1; i <= 3; i++) {
        acc += i;
    }
    printf("[L5] acc=%d\n", acc);
    uaf_12y_helper_entry(p);
}

/* ===== 第 4 跳 L4: 局部数组填充 ===== */
static void uaf_12y_L4(int *p) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i + 1;
    }
    printf("[L4] tmp[2]=%d\n", tmp[2]);
    uaf_12y_L5(p);
}

/* ===== 第 3 跳 L3: 指针别名转发 ===== */
static void uaf_12y_L3(int *p) {
    int *alias = p;

    printf("[L3] forwarding valid pointer\n");
    uaf_12y_L4(alias);
}

/* ===== 第 2 跳 L2: 循环累加噪音 ===== */
static void uaf_12y_L2(int *p) {
    int i;
    int acc = 0;

    for (i = 0; i < 2; i++) {
        acc += i * 5;
    }
    printf("[L2] acc=%d\n", acc);
    uaf_12y_L3(p);
}

/* ===== 第 1 跳 L1: 入口编排 + 空指针保护 ===== */
static void uaf_12y_L1(int *p) {
    if (p == NULL) {
        printf("[L1] null pointer, stop\n");
        return;
    }
    uaf_12y_L2(p);
}

int func_uaf_12_y(void) {
    printf("[MAIN] start 10-hop cross-file chain\n");

    int *slot = (int *)malloc(sizeof(int) * uaf_12y_SLOT_COUNT);
    if (slot == NULL) {
        printf("[MAIN] alloc failed\n");
        return 1;
    }
    int i;
    for (i = 0; i < uaf_12y_SLOT_COUNT; i++) {
        slot[i] = i;
    }
    printf("[MAIN] before use slot[0]=%d\n", slot[0]);

    /* 修复: 先让调用链在有效内存上完成处理, 释放推迟到使用之后 */
    uaf_12y_L1(slot);

    /* 使用完毕才释放, 并置空杜绝悬垂引用 */
    free(slot);
    slot = NULL;

    printf("[MAIN] done\n");
    return 0;	/* 合规 */
}
