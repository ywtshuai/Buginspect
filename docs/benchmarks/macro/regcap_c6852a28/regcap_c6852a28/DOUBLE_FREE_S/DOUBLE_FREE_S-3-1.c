/*************************************************************************************
文件名：double_free_1.c
规则号：SAGA DOUBLE_FREE_S
规则描述：双重释放
级别：——
内容：DOUBLE_FREE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DOUBLE_FREE_S-3-3.h"

/*************************************************************************************
函数名：func_dblfree_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    int  *samples;
    int   count;
} dblfree_1n_DataSet;

int func_dblfree_1_n(void) {
    dblfree_1n_DataSet *ds = (dblfree_1n_DataSet *)malloc(sizeof(dblfree_1n_DataSet));
    if (ds == NULL) {
        return -1;
    }
    ds->id = 1;
    ds->samples = (int *)malloc(16 * sizeof(int));
    if (ds->samples == NULL) {
        free(ds);
        return -1;
    }
    ds->count = 16;

    free(ds->samples);
    free(ds);                           /* 第一次释放 */

    /* BUG: ds 未置空, 再次释放 */
    free(ds);  /* 不合规 */            /* DOUBLE_FREE_S: ds 二次释放 */

    return 0;
}

/*************************************************************************************
函数名：func_dblfree_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    int  *samples;
    int   count;
} dblfree_1y_DataSet;

int func_dblfree_1_y(void) {
    dblfree_1y_DataSet *ds = (dblfree_1y_DataSet *)malloc(sizeof(dblfree_1y_DataSet));
    if (ds == NULL) {
        return -1;
    }
    ds->id = 1;
    ds->samples = (int *)malloc(16 * sizeof(int));
    if (ds->samples == NULL) {
        free(ds);
        ds = NULL;                      /* 修复: 释放后置空 */
        return -1;
    }
    ds->count = 16;

    free(ds->samples);
    ds->samples = NULL;                 /* 修复: 成员指针置空 */

    free(ds);
    ds = NULL;                          /* 修复: ds 置空, 后续释放被下面的判空拦截 */

    if (ds != NULL) {                   /* 修复: 释放前判空 */
        free(ds);
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    char *text;
    int   len;
} dblfree_2n_Message;

int func_dblfree_2_n(void) {
    dblfree_2n_Message *msg = (dblfree_2n_Message *)malloc(sizeof(dblfree_2n_Message));
    if (msg == NULL) {
        return -1;
    }
    msg->text = (char *)malloc(64);
    if (msg->text == NULL) {
        free(msg);
        return -1;
    }
    strcpy(msg->text, "hello");
    msg->len = 5;

    dblfree_2n_Message *alias = msg;               /* 建立别名 */

    free(msg->text);
    free(msg);                          /* 第一次释放 */

    /* BUG: 通过别名指针再次释放同一对象 */
    free(alias);  /* 不合规 */         /* DOUBLE_FREE_S: alias 与 msg 指向同一对象 */

    return 0;
}

/*************************************************************************************
函数名：func_dblfree_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    char *text;
    int   len;
} dblfree_2y_Message;

int func_dblfree_2_y(void) {
    dblfree_2y_Message *msg = (dblfree_2y_Message *)malloc(sizeof(dblfree_2y_Message));
    if (msg == NULL) {
        return -1;
    }
    msg->text = (char *)malloc(64);
    if (msg->text == NULL) {
        free(msg);
        return -1;
    }
    strcpy(msg->text, "hello");
    msg->len = 5;

    dblfree_2y_Message *alias = msg;               /* 建立别名 */

    free(msg->text);
    msg->text = NULL;
    free(msg);                          /* 第一次释放 */
    msg = NULL;                         /* 修复: 释放后置空 */
    alias = NULL;                       /* 修复: 同步置空别名 */

    if (alias != NULL) {                /* 修复: 释放前判空 */
        free(alias);
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int  *buffer;
    int   size;
    int   valid;
} dblfree_3n_Session;

int func_dblfree_3_n(void) {
    dblfree_3n_Session s = { NULL, 0, 0 };
    int i;

    s.buffer = (int *)malloc(8 * sizeof(int));
    if (s.buffer == NULL) {
        return -1;
    }
    s.size = 8;
    for (i = 0; i < s.size; i++) {
        s.buffer[i] = i;
    }

    /* 校验失败: 错误分支释放 buffer, 但未将 s.buffer 置空 */
    if (s.size < 16) {
        free(s.buffer);
        printf("[MAIN] session invalid, freed in error branch\n");
    } else {
        printf("[MAIN] session ok\n");
    }

    /* 统一清理段: 再次释放 s.buffer */
    free(s.buffer);  /* 不合规 */      /* DOUBLE_FREE_S: 错误分支已释放 */

    return 0;
}

/*************************************************************************************
函数名：func_dblfree_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int  *buffer;
    int   size;
    int   valid;
} dblfree_3y_Session;

int func_dblfree_3_y(void) {
    dblfree_3y_Session s = { NULL, 0, 0 };
    int i;

    s.buffer = (int *)malloc(8 * sizeof(int));
    if (s.buffer == NULL) {
        return -1;
    }
    s.size = 8;
    for (i = 0; i < s.size; i++) {
        s.buffer[i] = i;
    }

    /* 校验失败: 错误分支释放 buffer 并置空 */
    if (s.size < 16) {
        free(s.buffer);
        s.buffer = NULL;                /* 修复: 释放后置空 */
        printf("[MAIN] session invalid, freed in error branch\n");
    } else {
        printf("[MAIN] session ok\n");
    }

    /* 统一清理段: 释放前判空, 错误分支已置空故安全跳过 */
    if (s.buffer != NULL) {             /* 修复: 释放前判空 */
        free(s.buffer);
        s.buffer = NULL;
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *path;
} dblfree_4n_Entry;

int func_dblfree_4_n(void) {
    dblfree_4n_Entry *e = (dblfree_4n_Entry *)malloc(sizeof(dblfree_4n_Entry));
    if (e == NULL) {
        return -1;
    }
    e->id = 5;
    e->path = (char *)malloc(32);
    if (e->path == NULL) {
        free(e);
        return -1;
    }
    e->path[0] = '/';
    e->path[1] = '\0';

    free(e->path);
    free(e);                            /* 第一次释放 */

    /* BUG: 循环中反复释放已释放的 e */
    for (int i = 0; i < 3; i++) {
        free(e);  /* 不合规 */         /* DOUBLE_FREE_S: 第 i=0 次即二次释放 */
    }

    return 0;
}

/*************************************************************************************
函数名：func_dblfree_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *path;
} dblfree_4y_Entry;

int func_dblfree_4_y(void) {
    dblfree_4y_Entry *e = (dblfree_4y_Entry *)malloc(sizeof(dblfree_4y_Entry));
    if (e == NULL) {
        return -1;
    }
    e->id = 5;
    e->path = (char *)malloc(32);
    if (e->path == NULL) {
        free(e);
        return -1;
    }
    e->path[0] = '/';
    e->path[1] = '\0';

    free(e->path);
    e->path = NULL;
    free(e);                            /* 第一次释放 */
    e = NULL;                           /* 修复: 释放后置空 */

    for (int i = 0; i < 3; i++) {
        if (e != NULL) {                /* 修复: 释放前判空 */
            free(e);
            e = NULL;
        }
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   fd;
    char *tag;
} dblfree_5n_Handle;

/* 辅助函数: 关闭并释放句柄 */
static void dblfree_5n_handle_close(dblfree_5n_Handle *h) {
    if (h->tag != NULL) {
        free(h->tag);
        h->tag = NULL;
    }
    free(h);                            /* 辅助函数内释放 h */
}

int func_dblfree_5_n(void) {
    dblfree_5n_Handle *h = (dblfree_5n_Handle *)malloc(sizeof(dblfree_5n_Handle));
    if (h == NULL) {
        return -1;
    }
    h->fd = 3;
    h->tag = (char *)malloc(16);
    if (h->tag == NULL) {
        free(h);
        return -1;
    }
    h->tag[0] = 'H';
    h->tag[1] = '\0';

    dblfree_5n_handle_close(h);                    /* 辅助函数内已释放 h */

    /* BUG: 调用方再次释放同一指针 */
    free(h);  /* 不合规 */             /* DOUBLE_FREE_S: h 已在 handle_close 内释放 */

    return 0;
}

/*************************************************************************************
函数名：func_dblfree_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   fd;
    char *tag;
} dblfree_5y_Handle;

/* 辅助函数: 关闭并释放句柄 */
static void dblfree_5y_handle_close(dblfree_5y_Handle *h) {
    if (h->tag != NULL) {
        free(h->tag);
        h->tag = NULL;
    }
    free(h);                            /* 辅助函数内释放 h */
}

int func_dblfree_5_y(void) {
    dblfree_5y_Handle *h = (dblfree_5y_Handle *)malloc(sizeof(dblfree_5y_Handle));
    if (h == NULL) {
        return -1;
    }
    h->fd = 3;
    h->tag = (char *)malloc(16);
    if (h->tag == NULL) {
        free(h);
        return -1;
    }
    h->tag[0] = 'H';
    h->tag[1] = '\0';

    dblfree_5y_handle_close(h);                    /* 辅助函数内已释放 h */
    h = NULL;                           /* 修复: 调用方同步置空 */

    if (h != NULL) {                    /* 修复: 释放前判空 */
        free(h);
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *label;
    int   code;
} dblfree_6n_Device;

/* 辅助函数: 释放对象成员与对象本身 */
static void dblfree_6n_device_release(dblfree_6n_Device *d) {
    if (d->label != NULL) {
        free(d->label);
        d->label = NULL;
    }
    free(d);                                /* 辅助函数内释放 d */
}

int func_dblfree_6_n(void) {
    dblfree_6n_Device *dev = (dblfree_6n_Device *)malloc(sizeof(dblfree_6n_Device));
    int     i;
    int     ok;

    if (dev == NULL) {
        return -1;
    }
    dev->id = 11;
    dev->code = 0;
    dev->label = (char *)malloc(24);
    if (dev->label == NULL) {
        free(dev);
        return -1;
    }
    for (i = 0; i < 23; i++) {
        dev->label[i] = (char)('a' + (i % 26));
    }
    dev->label[23] = '\0';
    dev->code = 1;

    printf("[MAIN] device=%d label=%s\n", dev->id, dev->label);
    ok = (dev->code != 0);                  /* 释放前读取, 供分支使用 */

    dblfree_6n_device_release(dev);                    /* 辅助函数内已释放 dev */

    if (ok) {
        /* BUG: dev 已在 device_release 内释放, 此处二次释放(经分支) */
        free(dev);  /* 不合规 */           /* DOUBLE_FREE_S: dev 已释放 */
    }
    return 0;
}

/*************************************************************************************
函数名：func_dblfree_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *label;
    int   code;
} dblfree_6y_Device;

/* 辅助函数: 释放对象成员与对象本身 */
static void dblfree_6y_device_release(dblfree_6y_Device *d) {
    if (d->label != NULL) {
        free(d->label);
        d->label = NULL;
    }
    free(d);                                /* 辅助函数内释放 d */
}

int func_dblfree_6_y(void) {
    dblfree_6y_Device *dev = (dblfree_6y_Device *)malloc(sizeof(dblfree_6y_Device));
    int     i;
    int     ok;

    if (dev == NULL) {
        return -1;
    }
    dev->id = 11;
    dev->code = 0;
    dev->label = (char *)malloc(24);
    if (dev->label == NULL) {
        free(dev);
        return -1;
    }
    for (i = 0; i < 23; i++) {
        dev->label[i] = (char)('a' + (i % 26));
    }
    dev->label[23] = '\0';
    dev->code = 1;

    printf("[MAIN] device=%d label=%s\n", dev->id, dev->label);
    ok = (dev->code != 0);                  /* 释放前读取, 供分支使用 */

    dblfree_6y_device_release(dev);                    /* 辅助函数内已释放 dev */
    dev = NULL;                             /* 修复: 调用方同步置空 */

    if (ok && dev != NULL) {                /* 修复: 释放前判空 */
        free(dev);
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    int  *bucket;
    int   cap;
} dblfree_7n_Pool;

/* 辅助函数: 填充 pool 缓冲并返回校验和 */
static int dblfree_7n_pool_fill(dblfree_7n_Pool *p) {
    int i;
    int acc = 0;
    for (i = 0; i < p->cap; i++) {
        p->bucket[i] = i * 2;
        acc += p->bucket[i];
    }
    return acc;
}

int func_dblfree_7_n(void) {
    dblfree_7n_Pool *p = (dblfree_7n_Pool *)malloc(sizeof(dblfree_7n_Pool));
    int   i;
    int   sum;

    if (p == NULL) {
        return -1;
    }
    p->id = 21;
    p->cap = 6;
    p->bucket = (int *)malloc((size_t)p->cap * sizeof(int));
    if (p->bucket == NULL) {
        free(p);
        return -1;
    }

    sum = dblfree_7n_pool_fill(p);
    printf("[MAIN] id=%d sum=%d\n", p->id, sum);

    free(p->bucket);                        /* 第一次释放: bucket */

    /* BUG: 循环内每轮都释放同一指针, i==0 即二次释放 */
    for (i = 0; i < 3; i++) {
        if (i >= 0) {
            free(p->bucket);  /* 不合规 */  /* DOUBLE_FREE_S: bucket 已释放 */
        }
    }

    free(p);
    return 0;
}

/*************************************************************************************
函数名：func_dblfree_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    int  *bucket;
    int   cap;
} dblfree_7y_Pool;

/* 辅助函数: 填充 pool 缓冲并返回校验和 */
static int dblfree_7y_pool_fill(dblfree_7y_Pool *p) {
    int i;
    int acc = 0;
    for (i = 0; i < p->cap; i++) {
        p->bucket[i] = i * 2;
        acc += p->bucket[i];
    }
    return acc;
}

int func_dblfree_7_y(void) {
    dblfree_7y_Pool *p = (dblfree_7y_Pool *)malloc(sizeof(dblfree_7y_Pool));
    int   i;
    int   sum;

    if (p == NULL) {
        return -1;
    }
    p->id = 21;
    p->cap = 6;
    p->bucket = (int *)malloc((size_t)p->cap * sizeof(int));
    if (p->bucket == NULL) {
        free(p);
        return -1;
    }

    sum = dblfree_7y_pool_fill(p);
    printf("[MAIN] id=%d sum=%d\n", p->id, sum);

    free(p->bucket);                        /* 第一次释放: bucket */
    p->bucket = NULL;                       /* 修复: 释放后置空 */

    for (i = 0; i < 3; i++) {
        if (p->bucket != NULL) {            /* 修复: 释放前判空 */
            free(p->bucket);
            p->bucket = NULL;
        }
    }

    free(p);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 执行: 错误分支释放 path 后 goto 清理, 清理段再次释放 */
static int dblfree_8n_channel_run(int bad) {
    char *path = (char *)malloc(32);

    if (path == NULL) {
        return -1;
    }
    path[0] = '/';
    path[1] = '\0';
    printf("[RUN] path=%s\n", path);

    if (bad == 7) {
        free(path);                         /* 错误分支: 先释放 path */
        goto cleanup;
    }

    printf("[RUN] channel active\n");

cleanup:
    /* BUG: bad==7 路径下 path 已释放, 此处二次释放 */
    free(path);  /* 不合规 */              /* DOUBLE_FREE_S: path 已释放 */
    return 0;
}

int func_dblfree_8_n(void) {
    if (dblfree_8n_channel_run(7) != 0) {
        printf("[MAIN] run failed\n");
        return 1;
    }
    return 0;
}

/*************************************************************************************
函数名：func_dblfree_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 执行: 错误分支释放 path 后 goto 清理, 清理段判空后释放 */
static int dblfree_8y_channel_run(int bad) {
    char *path = (char *)malloc(32);

    if (path == NULL) {
        return -1;
    }
    path[0] = '/';
    path[1] = '\0';
    printf("[RUN] path=%s\n", path);

    if (bad == 7) {
        free(path);                         /* 错误分支: 先释放 path */
        path = NULL;                        /* 修复: 释放后置空 */
        goto cleanup;
    }

    printf("[RUN] channel active\n");

cleanup:
    if (path != NULL) {                     /* 修复: 释放前判空 */
        free(path);
        path = NULL;
    }
    return 0;
}

int func_dblfree_8_y(void) {
    if (dblfree_8y_channel_run(7) != 0) {
        printf("[MAIN] run failed\n");
        return 1;
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   mode;
    int  *raw;
    int   n;
} dblfree_9n_Frame;

/* 辅助函数: 循环填充帧数据 */
static void dblfree_9n_frame_fill(dblfree_9n_Frame *f) {
    int i;
    for (i = 0; i < f->n; i++) {
        f->raw[i] = i + f->mode;
    }
}

/* 回收: 按标志选择回收路径 */
static int dblfree_9n_frame_release(dblfree_9n_Frame *f, int clean) {
    if (clean) {
        free(f->raw);                       /* 分支一: 释放一次 */
        f->raw = NULL;
    } else {
        free(f->raw);                       /* 分支二: 先释放一次 */
        free(f->raw);  /* 不合规 */        /* DOUBLE_FREE_S: raw 已释放 */
    }
    return 0;
}

int func_dblfree_9_n(void) {
    dblfree_9n_Frame f;
    int   i;

    f.mode = 2;
    f.n = 5;
    f.raw = (int *)malloc((size_t)f.n * sizeof(int));
    if (f.raw == NULL) {
        return -1;
    }
    dblfree_9n_frame_fill(&f);

    for (i = 0; i < f.n; i++) {
        printf("[MAIN] raw[%d]=%d\n", i, f.raw[i]);
    }

    dblfree_9n_frame_release(&f, 0);                   /* clean==0 走重复释放分支 */
    return 0;
}

/*************************************************************************************
函数名：func_dblfree_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   mode;
    int  *raw;
    int   n;
} dblfree_9y_Frame;

/* 辅助函数: 循环填充帧数据 */
static void dblfree_9y_frame_fill(dblfree_9y_Frame *f) {
    int i;
    for (i = 0; i < f->n; i++) {
        f->raw[i] = i + f->mode;
    }
}

/* 回收: 按标志选择回收路径 */
static int dblfree_9y_frame_release(dblfree_9y_Frame *f, int clean) {
    if (clean) {
        free(f->raw);                       /* 分支一: 释放一次 */
        f->raw = NULL;
    } else {
        free(f->raw);                       /* 分支二: 先释放一次 */
        f->raw = NULL;                      /* 修复: 释放后置空 */
        if (f->raw != NULL) {               /* 修复: 释放前判空 */
            free(f->raw);
            f->raw = NULL;
        }
    }
    return 0;
}

int func_dblfree_9_y(void) {
    dblfree_9y_Frame f;
    int   i;

    f.mode = 2;
    f.n = 5;
    f.raw = (int *)malloc((size_t)f.n * sizeof(int));
    if (f.raw == NULL) {
        return -1;
    }
    dblfree_9y_frame_fill(&f);

    for (i = 0; i < f.n; i++) {
        printf("[MAIN] raw[%d]=%d\n", i, f.raw[i]);
    }

    dblfree_9y_frame_release(&f, 0);                   /* clean==0 走释放分支 */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    char *primary;                          /* 主引用 */
    char *mirror;                           /* 镜像引用, 与 primary 别名 */
    int   len;
} dblfree_10n_Bundle;

/* 辅助函数: 循环填充缓冲 */
static void dblfree_10n_bundle_fill(char *buf, int len) {
    int i;
    for (i = 0; i < len - 1; i++) {
        buf[i] = (char)('A' + (i % 26));
    }
    buf[len - 1] = '\0';
}

int func_dblfree_10_n(void) {
    dblfree_10n_Bundle b;

    b.len = 24;
    b.primary = (char *)malloc((size_t)b.len);
    if (b.primary == NULL) {
        return -1;
    }
    dblfree_10n_bundle_fill(b.primary, b.len);
    b.mirror = b.primary;                   /* 建立别名: 两字段指向同一缓冲 */

    printf("[MAIN] %s %s\n", b.primary, b.mirror);

    free(b.primary);                        /* 第一次释放 */
    free(b.mirror);  /* 不合规 */          /* DOUBLE_FREE_S: mirror 与 primary 别名 */
    return 0;
}

/*************************************************************************************
函数名：func_dblfree_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    char *primary;                          /* 主引用 */
    char *mirror;                           /* 镜像引用, 与 primary 别名 */
    int   len;
} dblfree_10y_Bundle;

/* 辅助函数: 循环填充缓冲 */
static void dblfree_10y_bundle_fill(char *buf, int len) {
    int i;
    for (i = 0; i < len - 1; i++) {
        buf[i] = (char)('A' + (i % 26));
    }
    buf[len - 1] = '\0';
}

int func_dblfree_10_y(void) {
    dblfree_10y_Bundle b;

    b.len = 24;
    b.primary = (char *)malloc((size_t)b.len);
    if (b.primary == NULL) {
        return -1;
    }
    dblfree_10y_bundle_fill(b.primary, b.len);
    b.mirror = b.primary;                   /* 建立别名: 两字段指向同一缓冲 */

    printf("[MAIN] %s %s\n", b.primary, b.mirror);

    free(b.primary);                        /* 第一次释放 */
    b.primary = NULL;                       /* 修复: 主引用置空 */
    b.mirror = NULL;                        /* 修复: 镜像引用同步置空 */

    if (b.mirror != NULL) {                 /* 修复: 释放前判空 */
        free(b.mirror);
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_dblfree_11_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define dblfree_11n_SLOT_COUNT 4

/* ===== 第 5 跳 L5: 循环聚合噪音, 指针原样下传 ===== */
static void dblfree_11n_L5(int *p) {
    int i;
    int acc = 0;

    for (i = 1; i <= 3; i++) {
        acc += i;
    }
    printf("[L5] acc=%d\n", acc);
    dblfree_11n_helper_entry(p);
}

/* ===== 第 4 跳 L4: 局部数组填充 ===== */
static void dblfree_11n_L4(int *p) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = (i + 1) * 4;
    }
    printf("[L4] tmp[2]=%d\n", tmp[2]);
    dblfree_11n_L5(p);
}

/* ===== 第 3 跳 L3: 指针别名转发 ===== */
static void dblfree_11n_L3(int *p) {
    int *alias = p;

    printf("[L3] forwarding slot\n");
    dblfree_11n_L4(alias);
}

/* ===== 第 2 跳 L2: 循环累加噪音 ===== */
static void dblfree_11n_L2(int *p) {
    int i;
    int acc = 0;

    for (i = 0; i < 2; i++) {
        acc += i * 7;
    }
    printf("[L2] acc=%d\n", acc);
    dblfree_11n_L3(p);
}

/* ===== 第 1 跳 L1: 入口编排 + 空指针保护 ===== */
static void dblfree_11n_L1(int *p) {
    if (p == NULL) {
        printf("[L1] null pointer, stop\n");
        return;
    }
    dblfree_11n_L2(p);
}

int func_dblfree_11_n(void) {
    printf("[MAIN] start 10-hop cross-file chain\n");

    int *slot = (int *)malloc(sizeof(int) * dblfree_11n_SLOT_COUNT);
    if (slot == NULL) {
        printf("[MAIN] alloc failed\n");
        return 1;
    }
    int i;
    for (i = 0; i < dblfree_11n_SLOT_COUNT; i++) {
        slot[i] = (i + 1) * 5;
    }
    printf("[MAIN] before release slot[0]=%d\n", slot[0]);

    /* 指针沿 10 跳链下传, 链尾错误地释放两次 */
    dblfree_11n_L1(slot);

    printf("[MAIN] done\n");
    return 0;
}

/*************************************************************************************
函数名：func_dblfree_11_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define dblfree_11y_SLOT_COUNT 4

/* ===== 第 5 跳 L5: 循环聚合噪音 ===== */
static void dblfree_11y_L5(int *p) {
    int i;
    int acc = 0;

    for (i = 1; i <= 3; i++) {
        acc += i;
    }
    printf("[L5] acc=%d\n", acc);
    dblfree_11y_helper_entry(p);
}

/* ===== 第 4 跳 L4: 局部数组填充 ===== */
static void dblfree_11y_L4(int *p) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = (i + 1) * 4;
    }
    printf("[L4] tmp[2]=%d\n", tmp[2]);
    dblfree_11y_L5(p);
}

/* ===== 第 3 跳 L3: 指针别名转发 ===== */
static void dblfree_11y_L3(int *p) {
    int *alias = p;

    printf("[L3] forwarding slot\n");
    dblfree_11y_L4(alias);
}

/* ===== 第 2 跳 L2: 循环累加噪音 ===== */
static void dblfree_11y_L2(int *p) {
    int i;
    int acc = 0;

    for (i = 0; i < 2; i++) {
        acc += i * 7;
    }
    printf("[L2] acc=%d\n", acc);
    dblfree_11y_L3(p);
}

/* ===== 第 1 跳 L1: 入口编排 + 空指针保护 ===== */
static void dblfree_11y_L1(int *p) {
    if (p == NULL) {
        printf("[L1] null pointer, stop\n");
        return;
    }
    dblfree_11y_L2(p);
}

int func_dblfree_11_y(void) {
    printf("[MAIN] start 10-hop cross-file chain\n");

    int *slot = (int *)malloc(sizeof(int) * dblfree_11y_SLOT_COUNT);
    if (slot == NULL) {
        printf("[MAIN] alloc failed\n");
        return 1;
    }
    int i;
    for (i = 0; i < dblfree_11y_SLOT_COUNT; i++) {
        slot[i] = (i + 1) * 5;
    }
    printf("[MAIN] before release slot[0]=%d\n", slot[0]);

    dblfree_11y_L1(slot);

    printf("[MAIN] done\n");
    return 0;	/* 合规 */
}
