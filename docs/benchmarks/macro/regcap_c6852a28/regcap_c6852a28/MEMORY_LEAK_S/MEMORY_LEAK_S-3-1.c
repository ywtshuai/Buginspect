/*************************************************************************************
文件名：memory_leak_1.c
规则号：SAGA MEMORY_LEAK_S
规则描述：有效生存期后未释放内存
级别：——
内容：MEMORY_LEAK_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MEMORY_LEAK_S-3-3.h"

/*************************************************************************************
函数名：func_memleak_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *payload;
    int   length;
} memleak_1n_Packet;

/* 第二层: 依据长度分配 payload 缓冲区 */
static void memleak_1n_packet_set_payload(memleak_1n_Packet *pkt, int len) {
    pkt->payload = (char *)malloc(len);
    if (pkt->payload == NULL) {
        return;
    }
    memset(pkt->payload, 0, len);
    pkt->length = len;
}

/* 第一层: 分配 Packet 对象并填充, 返回给调用方 */
static memleak_1n_Packet *memleak_1n_packet_create(int id, int len) {
    memleak_1n_Packet *pkt = (memleak_1n_Packet *)malloc(sizeof(memleak_1n_Packet));
    if (pkt == NULL) {
        return NULL;
    }
    pkt->id = id;
    memleak_1n_packet_set_payload(pkt, len);
    return pkt;
}

int func_memleak_1_n(void) {
    memleak_1n_Packet *p = memleak_1n_packet_create(1001, 64);

    if (p != NULL) {
        printf("[MAIN] packet id=%d len=%d\n", p->id, p->length);
    }

    /* 使用后未 free(p->payload) 与 free(p), 生命周期结束时内存未释放 */
    return 0;  /* 不合规 */  /* MEMORY_LEAK_S: p / p->payload 未释放 */
}

/*************************************************************************************
函数名：func_memleak_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    char *payload;
    int   length;
} memleak_1y_Packet;

/* 第二层: 依据长度分配 payload 缓冲区 */
static void memleak_1y_packet_set_payload(memleak_1y_Packet *pkt, int len) {
    pkt->payload = (char *)malloc(len);
    if (pkt->payload == NULL) {
        return;
    }
    memset(pkt->payload, 0, len);
    pkt->length = len;
}

/* 第一层: 分配 Packet 对象并填充, 返回给调用方 */
static memleak_1y_Packet *memleak_1y_packet_create(int id, int len) {
    memleak_1y_Packet *pkt = (memleak_1y_Packet *)malloc(sizeof(memleak_1y_Packet));
    if (pkt == NULL) {
        return NULL;
    }
    pkt->id = id;
    memleak_1y_packet_set_payload(pkt, len);
    return pkt;
}

/* 辅助函数: 释放 Packet 对象及其 payload 缓冲 */
static void memleak_1y_packet_destroy(memleak_1y_Packet *pkt) {
    if (pkt == NULL) {
        return;
    }
    free(pkt->payload);                 /* 修复: 先释放成员缓冲 */
    pkt->payload = NULL;
    free(pkt);                          /* 修复: 再释放对象本身 */
}

int func_memleak_1_y(void) {
    memleak_1y_Packet *p = memleak_1y_packet_create(1001, 64);

    if (p != NULL) {
        printf("[MAIN] packet id=%d len=%d\n", p->id, p->length);
    }

    memleak_1y_packet_destroy(p);                  /* 修复: 生命周期结束前释放全部堆内存 */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 计算模块: 依次申请输入/输出缓冲, 阶段2失败时 in 未释放即返回 */
static int memleak_2n_compute(int stage) {
    char *in = (char *)malloc(32);
    if (in == NULL) {
        return -1;
    }
    strcpy(in, "input-data");

    char *out = (char *)malloc(64);
    if (out == NULL) {
        free(in);                       /* 本分支已正确回滚 */
        return -1;
    }

    if (stage == 2) {
        return -1;                      /* 错误分支: in / out 均未释放 */
    }

    printf("[COMPUTE] in=%s out=%p\n", in, (void *)out);
    free(in);
    free(out);
    return 0;
}  /* 不合规 */  /* MEMORY_LEAK_S: stage==2 路径泄漏 in 与 out */

int func_memleak_2_n(void) {
    if (memleak_2n_compute(2) != 0) {
        printf("[MAIN] compute failed, error path leaks memory\n");
    }
    return 0;
}

/*************************************************************************************
函数名：func_memleak_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 计算模块: 依次申请输入/输出缓冲, 任一失败路径均完整回滚 */
static int memleak_2y_compute(int stage) {
    char *in = (char *)malloc(32);
    if (in == NULL) {
        return -1;
    }
    strcpy(in, "input-data");

    char *out = (char *)malloc(64);
    if (out == NULL) {
        free(in);                       /* 本分支已正确回滚 */
        return -1;
    }

    if (stage == 2) {
        free(out);                      /* 修复: 错误分支回滚 out */
        free(in);                       /* 修复: 错误分支回滚 in */
        return -1;
    }

    printf("[COMPUTE] in=%s out=%p\n", in, (void *)out);
    free(in);
    free(out);
    return 0;
}

int func_memleak_2_y(void) {
    if (memleak_2y_compute(2) != 0) {
        printf("[MAIN] compute failed, error path reclaimed memory\n");
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 两步加载: buf 先指向第一块数据, 校验后又直接改指向第二块 */
static char *memleak_3n_load_and_merge(int second_size) {
    char *buf = (char *)malloc(64);
    if (buf == NULL) {
        return NULL;
    }
    strcpy(buf, "first-block");

    /* BUG: 未保存旧指针就把 buf 重新指向新内存, 第一块永久泄漏 */
    buf = (char *)malloc(second_size);  /* 不合规 */  /* MEMORY_LEAK_S: 第一块 64 字节失去引用 */
    if (buf == NULL) {
        return NULL;
    }
    strcpy(buf, "second-block");

    return buf;
}

int func_memleak_3_n(void) {
    char *merged = memleak_3n_load_and_merge(32);

    if (merged != NULL) {
        printf("[MAIN] merged=%s\n", merged);
        free(merged);                   /* 仅释放了第二块 */
    }
    return 0;
}

/*************************************************************************************
函数名：func_memleak_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 两步加载: buf 先指向第一块数据, 校验后释放旧块再改指向第二块 */
static char *memleak_3y_load_and_merge(int second_size) {
    char *buf = (char *)malloc(64);
    if (buf == NULL) {
        return NULL;
    }
    strcpy(buf, "first-block");

    free(buf);                          /* 修复: 重赋值前先释放第一块 */
    buf = (char *)malloc(second_size);
    if (buf == NULL) {
        return NULL;
    }
    strcpy(buf, "second-block");

    return buf;
}

int func_memleak_3_y(void) {
    char *merged = memleak_3y_load_and_merge(32);

    if (merged != NULL) {
        printf("[MAIN] merged=%s\n", merged);
        free(merged);                   /* 释放最终缓冲 */
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 逐条处理: 每轮 malloc, 处理完未 free 即进入下一轮 */
static int memleak_4n_batch_process(int count) {
    int total = 0;
    int i;

    for (i = 0; i < count; i++) {
        char *tmp = (char *)malloc(128);  /* 不合规 */  /* MEMORY_LEAK_S: 每轮申请的 tmp 均泄漏 */
        if (tmp == NULL) {
            return -1;
        }
        memset(tmp, 'A' + (i % 26), 127);
        tmp[127] = '\0';
        total += (int)strlen(tmp);
        /* BUG: 本轮 tmp 未释放, 下轮被重新赋值导致泄漏 */
    }

    return total;
}

int func_memleak_4_n(void) {
    int sum = memleak_4n_batch_process(8);
    printf("[MAIN] processed total=%d\n", sum);
    return 0;
}

/*************************************************************************************
函数名：func_memleak_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 逐条处理: 每轮 malloc, 处理完立即 free */
static int memleak_4y_batch_process(int count) {
    int total = 0;
    int i;

    for (i = 0; i < count; i++) {
        char *tmp = (char *)malloc(128);
        if (tmp == NULL) {
            return -1;
        }
        memset(tmp, 'A' + (i % 26), 127);
        tmp[127] = '\0';
        total += (int)strlen(tmp);
        free(tmp);                      /* 修复: 本轮使用完毕立即释放 */
        tmp = NULL;
    }

    return total;
}

int func_memleak_4_y(void) {
    int sum = memleak_4y_batch_process(8);
    printf("[MAIN] processed total=%d\n", sum);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 第二层: 逐行分配缓冲并填充 */
static int memleak_5n_fill_rows(int **rows, int n) {
    int i;
    for (i = 0; i < n; i++) {
        rows[i] = (int *)malloc(8 * sizeof(int));
        if (rows[i] == NULL) {
            return -1;
        }
        rows[i][0] = i;
    }
    return 0;
}

/* 第一层: 分配行指针数组, 填充后仅释放各行, 遗漏数组本身 */
static int memleak_5n_run(int n) {
    int **rows = (int **)malloc(n * sizeof(int *));
    if (rows == NULL) {
        return -1;
    }

    if (memleak_5n_fill_rows(rows, n) != 0) {
        free(rows);
        return -1;
    }

    printf("[RUN] rows[0][0]=%d\n", rows[0][0]);

    {
        int i;
        for (i = 0; i < n; i++) {
            free(rows[i]);              /* 仅释放各行缓冲 */
        }
    }
    /* BUG: 遗漏 free(rows), 行指针数组本身泄漏 */
    return 0;
}  /* 不合规 */  /* MEMORY_LEAK_S: rows 行指针数组未释放 */

int func_memleak_5_n(void) {
    return memleak_5n_run(4);
}

/*************************************************************************************
函数名：func_memleak_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 第二层: 逐行分配缓冲并填充 */
static int memleak_5y_fill_rows(int **rows, int n) {
    int i;
    for (i = 0; i < n; i++) {
        rows[i] = (int *)malloc(8 * sizeof(int));
        if (rows[i] == NULL) {
            return -1;
        }
        rows[i][0] = i;
    }
    return 0;
}

/* 第一层: 分配行指针数组, 填充后释放各行与数组本身 */
static int memleak_5y_run(int n) {
    int **rows = (int **)malloc(n * sizeof(int *));
    if (rows == NULL) {
        return -1;
    }

    if (memleak_5y_fill_rows(rows, n) != 0) {
        free(rows);
        return -1;
    }

    printf("[RUN] rows[0][0]=%d\n", rows[0][0]);

    {
        int i;
        for (i = 0; i < n; i++) {
            free(rows[i]);              /* 释放各行缓冲 */
        }
    }
    free(rows);                         /* 修复: 补释放行指针数组本身 */
    return 0;
}

int func_memleak_5_y(void) {
    return memleak_5y_run(4);	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 第三级: 以递增字母填充缓冲 */
static void memleak_6n_fill_pattern(char *buf, int len, int seed) {
    int i;
    for (i = 0; i < len - 1; i++) {
        buf[i] = (char)('A' + ((i + seed) % 26));
    }
    buf[len - 1] = '\0';
}

/* 第二级: 申请中间缓冲并校验长度 */
static char *memleak_6n_make_middle(int len, int fail) {
    char *mid = (char *)malloc((size_t)len);
    if (mid == NULL) {
        return NULL;
    }
    memleak_6n_fill_pattern(mid, len, 3);
    if (fail) {
        free(mid);                      /* 本分支已正确回滚 */
        return NULL;
    }
    return mid;
}

/* 第一级: 依次申请 head/mid/tail, 失败经 goto 清理 */
static int memleak_6n_session_open(const char *name, int len, int bad) {
    char *head = (char *)malloc(16);
    if (head == NULL) {
        return -1;
    }
    strcpy(head, name);

    char *mid = memleak_6n_make_middle(len, bad);
    if (mid == NULL) {
        free(head);
        return -1;
    }

    char *tail = (char *)malloc(16);
    if (tail == NULL) {
        free(mid);
        free(head);
        return -1;
    }
    strcpy(tail, "TAIL");

    if (bad == 9) {
        goto cleanup;                   /* 错误分支: mid 未释放 */
    }

    printf("[OPEN] %s/%s/%s\n", head, mid, tail);
    free(tail);
    free(mid);
    free(head);
    return 0;

cleanup:
    free(head);
    return -1;
}  /* 不合规 */  /* MEMORY_LEAK_S: bad==9 路径泄漏 mid */

int func_memleak_6_n(void) {
    if (memleak_6n_session_open("session", 48, 9) != 0) {
        printf("[MAIN] session open aborted on error path\n");
    }
    return 0;
}

/*************************************************************************************
函数名：func_memleak_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 第三级: 以递增字母填充缓冲 */
static void memleak_6y_fill_pattern(char *buf, int len, int seed) {
    int i;
    for (i = 0; i < len - 1; i++) {
        buf[i] = (char)('A' + ((i + seed) % 26));
    }
    buf[len - 1] = '\0';
}

/* 第二级: 申请中间缓冲并校验长度 */
static char *memleak_6y_make_middle(int len, int fail) {
    char *mid = (char *)malloc((size_t)len);
    if (mid == NULL) {
        return NULL;
    }
    memleak_6y_fill_pattern(mid, len, 3);
    if (fail) {
        free(mid);                      /* 本分支已正确回滚 */
        return NULL;
    }
    return mid;
}

/* 第一级: 依次申请 head/mid/tail, 失败经 goto 清理 */
static int memleak_6y_session_open(const char *name, int len, int bad) {
    char *head = (char *)malloc(16);
    if (head == NULL) {
        return -1;
    }
    strcpy(head, name);

    char *mid = memleak_6y_make_middle(len, bad);
    if (mid == NULL) {
        free(head);
        return -1;
    }

    char *tail = (char *)malloc(16);
    if (tail == NULL) {
        free(mid);
        free(head);
        return -1;
    }
    strcpy(tail, "TAIL");

    if (bad == 9) {
        goto cleanup;                   /* 错误分支: 统一到清理段回滚 */
    }

    printf("[OPEN] %s/%s/%s\n", head, mid, tail);
    free(tail);
    free(mid);
    free(head);
    return 0;

cleanup:
    free(tail);                         /* 修复: 回滚 tail */
    free(mid);                          /* 修复: 回滚 mid */
    free(head);                         /* 修复: 回滚 head */
    return -1;
}

int func_memleak_6_y(void) {
    if (memleak_6y_session_open("session", 48, 9) != 0) {
        printf("[MAIN] session open aborted, error path reclaimed memory\n");
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 申请缓冲并以指定种子填充 */
static char *memleak_7n_make_buffer(int len, int seed) {
    char *p = (char *)malloc((size_t)len);
    int i;
    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < len - 1; i++) {
        p[i] = (char)('a' + ((i + seed) % 26));
    }
    p[len - 1] = '\0';
    return p;
}

/* 装载流程: 先取基础缓冲, 校验通过后再取扩展缓冲覆盖同一指针 */
static int memleak_7n_load_chain(int base_len, int ext_len) {
    char *buf = memleak_7n_make_buffer(base_len, 0);
    if (buf == NULL) {
        return -1;
    }

    if (base_len < 8) {
        printf("[LOAD] base too small: %s\n", buf);
        free(buf);
        return -1;
    }
    printf("[LOAD] base=%s\n", buf);

    /* BUG: 未释放旧的 buf 即重新赋值, 基础缓冲永久失去引用 */
    buf = memleak_7n_make_buffer(ext_len, 5);  /* 不合规 */  /* MEMORY_LEAK_S: 基础缓冲失去引用 */
    if (buf == NULL) {
        return -1;
    }
    printf("[LOAD] ext=%s\n", buf);

    free(buf);                          /* 仅释放了扩展缓冲 */
    return 0;
}

int func_memleak_7_n(void) {
    if (memleak_7n_load_chain(32, 64) != 0) {
        printf("[MAIN] load chain failed\n");
        return 1;
    }
    return 0;
}

/*************************************************************************************
函数名：func_memleak_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 申请缓冲并以指定种子填充 */
static char *memleak_7y_make_buffer(int len, int seed) {
    char *p = (char *)malloc((size_t)len);
    int i;
    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < len - 1; i++) {
        p[i] = (char)('a' + ((i + seed) % 26));
    }
    p[len - 1] = '\0';
    return p;
}

/* 装载流程: 先取基础缓冲, 校验通过后释放旧块再取扩展缓冲 */
static int memleak_7y_load_chain(int base_len, int ext_len) {
    char *buf = memleak_7y_make_buffer(base_len, 0);
    if (buf == NULL) {
        return -1;
    }

    if (base_len < 8) {
        printf("[LOAD] base too small: %s\n", buf);
        free(buf);
        return -1;
    }
    printf("[LOAD] base=%s\n", buf);

    free(buf);                          /* 修复: 重赋值前先释放基础缓冲 */
    buf = memleak_7y_make_buffer(ext_len, 5);
    if (buf == NULL) {
        return -1;
    }
    printf("[LOAD] ext=%s\n", buf);

    free(buf);                          /* 释放扩展缓冲 */
    return 0;
}

int func_memleak_7_y(void) {
    if (memleak_7y_load_chain(32, 64) != 0) {
        printf("[MAIN] load chain failed\n");
        return 1;
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    int   hits;
} memleak_8n_Counter;

/* 辅助函数: 循环统计缓存中的字母数量 */
static int memleak_8n_count_letters(const char *cache, int len) {
    int i;
    int n = 0;
    for (i = 0; i < len - 1; i++) {
        if (cache[i] >= 'a' && cache[i] <= 'z') {
            n++;
        }
    }
    return n;
}

/* 统计入口: 仅在 need_cache 时申请缓存, 互补分支提前释放 */
static int memleak_8n_counter_scan(memleak_8n_Counter *ctr, int need_cache) {
    char *cache = NULL;

    if (need_cache) {
        cache = (char *)malloc(32);
        if (cache == NULL) {
            return -1;
        }
        {
            int i;
            for (i = 0; i < 31; i++) {
                cache[i] = (char)('a' + (i % 26));
            }
            cache[31] = '\0';
        }
        ctr->hits = memleak_8n_count_letters(cache, 32);
    }

    if (!need_cache) {
        free(cache);                    /* 互补分支: cache 本为 NULL */
        return 0;
    }

    printf("[SCAN] id=%d hits=%d\n", ctr->id, ctr->hits);
    /* BUG: need_cache 路径下 cache 未释放, 随函数结束泄漏 */
    return 0;
}  /* 不合规 */  /* MEMORY_LEAK_S: need_cache 路径泄漏 cache */

int func_memleak_8_n(void) {
    memleak_8n_Counter ctr;

    ctr.id = 100;
    ctr.hits = 0;

    if (memleak_8n_counter_scan(&ctr, 1) != 0) {
        printf("[MAIN] scan failed\n");
        return 1;
    }
    return 0;
}

/*************************************************************************************
函数名：func_memleak_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int   id;
    int   hits;
} memleak_8y_Counter;

/* 辅助函数: 循环统计缓存中的字母数量 */
static int memleak_8y_count_letters(const char *cache, int len) {
    int i;
    int n = 0;
    for (i = 0; i < len - 1; i++) {
        if (cache[i] >= 'a' && cache[i] <= 'z') {
            n++;
        }
    }
    return n;
}

/* 统计入口: 仅在 need_cache 时申请缓存, 收尾时统一释放 */
static int memleak_8y_counter_scan(memleak_8y_Counter *ctr, int need_cache) {
    char *cache = NULL;

    if (need_cache) {
        cache = (char *)malloc(32);
        if (cache == NULL) {
            return -1;
        }
        {
            int i;
            for (i = 0; i < 31; i++) {
                cache[i] = (char)('a' + (i % 26));
            }
            cache[31] = '\0';
        }
        ctr->hits = memleak_8y_count_letters(cache, 32);
    }

    printf("[SCAN] id=%d hits=%d\n", ctr->id, ctr->hits);
    free(cache);                        /* 修复: 统一释放, cache 为 NULL 时 free 安全 */
    cache = NULL;
    return 0;
}

int func_memleak_8_y(void) {
    memleak_8y_Counter ctr;

    ctr.id = 100;
    ctr.hits = 0;

    if (memleak_8y_counter_scan(&ctr, 1) != 0) {
        printf("[MAIN] scan failed\n");
        return 1;
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 按模式字符循环填充缓冲 */
static void memleak_9n_mode_pattern(char *buf, int len, char mode) {
    int i;
    int off = (int)(mode - 'A');
    for (i = 0; i < len - 1; i++) {
        buf[i] = (char)('a' + ((i + off) % 26));
    }
    buf[len - 1] = '\0';
}

/* 生成报文: 基础缓冲按 good 决定走 if/else, mode==1 时重分配 */
static int memleak_9n_build_message(int good, int mode) {
    char *buf;
    int   size;

    if (good) {
        size = 24;
        buf = (char *)malloc((size_t)size);
        if (buf == NULL) {
            return -1;
        }
        memleak_9n_mode_pattern(buf, size, 'A');
    } else {
        size = 32;
        buf = (char *)malloc((size_t)size);
        if (buf == NULL) {
            return -1;
        }
        memleak_9n_mode_pattern(buf, size, 'B');
    }
    printf("[BUILD] base=%s\n", buf);

    switch (mode) {
        case 1:
            /* BUG: 未释放基础缓冲即重新赋值, 旧缓冲永久失去引用 */
            buf = (char *)malloc(48);  /* 不合规 */  /* MEMORY_LEAK_S: 基础缓冲失去引用 */
            if (buf == NULL) {
                return -1;
            }
            memleak_9n_mode_pattern(buf, 48, 'C');
            break;
        default:
            break;
    }
    printf("[BUILD] final=%s\n", buf);

    free(buf);                          /* 仅释放最终缓冲 */
    return 0;
}

int func_memleak_9_n(void) {
    int modes[3] = { 0, 1, 2 };
    int i;

    for (i = 0; i < 3; i++) {
        if (memleak_9n_build_message(1, modes[i]) != 0) {
            return 1;
        }
    }

    if (memleak_9n_build_message(0, 1) != 0) {
        return 1;
    }
    return 0;
}

/*************************************************************************************
函数名：func_memleak_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 按模式字符循环填充缓冲 */
static void memleak_9y_mode_pattern(char *buf, int len, char mode) {
    int i;
    int off = (int)(mode - 'A');
    for (i = 0; i < len - 1; i++) {
        buf[i] = (char)('a' + ((i + off) % 26));
    }
    buf[len - 1] = '\0';
}

/* 生成报文: 基础缓冲按 good 决定走 if/else, mode==1 时释放旧块后重分配 */
static int memleak_9y_build_message(int good, int mode) {
    char *buf;
    int   size;

    if (good) {
        size = 24;
        buf = (char *)malloc((size_t)size);
        if (buf == NULL) {
            return -1;
        }
        memleak_9y_mode_pattern(buf, size, 'A');
    } else {
        size = 32;
        buf = (char *)malloc((size_t)size);
        if (buf == NULL) {
            return -1;
        }
        memleak_9y_mode_pattern(buf, size, 'B');
    }
    printf("[BUILD] base=%s\n", buf);

    switch (mode) {
        case 1:
            free(buf);                  /* 修复: 重分配前先释放基础缓冲 */
            buf = (char *)malloc(48);
            if (buf == NULL) {
                return -1;
            }
            memleak_9y_mode_pattern(buf, 48, 'C');
            break;
        default:
            break;
    }
    printf("[BUILD] final=%s\n", buf);

    free(buf);                          /* 释放最终缓冲 */
    return 0;
}

int func_memleak_9_y(void) {
    int modes[3] = { 0, 1, 2 };
    int i;

    for (i = 0; i < 3; i++) {
        if (memleak_9y_build_message(1, modes[i]) != 0) {
            return 1;
        }
    }

    if (memleak_9y_build_message(0, 1) != 0) {
        return 1;
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 读取输入并写入结果缓冲 */
static void memleak_10n_task_compute(const char *input, char *result, int n) {
    int i;
    int acc = 0;
    for (i = 0; i < n && input[i] != '\0'; i++) {
        acc += (int)(unsigned char)input[i];
        result[i] = (char)('A' + (acc % 26));
    }
    result[n - 1] = '\0';
}

/* 任务执行: 申请输入/结果两块堆缓冲, 只释放输入 */
static int memleak_10n_task_run(const char *src, int n) {
    char *input = (char *)malloc((size_t)n);
    if (input == NULL) {
        return -1;
    }
    char *result = (char *)malloc((size_t)n);
    if (result == NULL) {
        free(input);
        return -1;
    }

    strncpy(input, src, (size_t)(n - 1));
    input[n - 1] = '\0';
    memleak_10n_task_compute(input, result, n);
    printf("[RUN] in=%s out=%s\n", input, result);

    /* BUG: 仅释放 input, result 缓冲随函数结束泄漏 */
    free(input);
    return 0;
}  /* 不合规 */  /* MEMORY_LEAK_S: result 缓冲未释放 */

int func_memleak_10_n(void) {
    if (memleak_10n_task_run("payload", 32) != 0) {
        printf("[MAIN] task failed\n");
        return 1;
    }
    return 0;
}

/*************************************************************************************
函数名：func_memleak_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 辅助函数: 读取输入并写入结果缓冲 */
static void memleak_10y_task_compute(const char *input, char *result, int n) {
    int i;
    int acc = 0;
    for (i = 0; i < n && input[i] != '\0'; i++) {
        acc += (int)(unsigned char)input[i];
        result[i] = (char)('A' + (acc % 26));
    }
    result[n - 1] = '\0';
}

/* 任务执行: 申请输入/结果两块堆缓冲, 收尾时全部释放 */
static int memleak_10y_task_run(const char *src, int n) {
    char *input = (char *)malloc((size_t)n);
    if (input == NULL) {
        return -1;
    }
    char *result = (char *)malloc((size_t)n);
    if (result == NULL) {
        free(input);
        return -1;
    }

    strncpy(input, src, (size_t)(n - 1));
    input[n - 1] = '\0';
    memleak_10y_task_compute(input, result, n);
    printf("[RUN] in=%s out=%s\n", input, result);

    free(result);                       /* 修复: 释放结果缓冲 */
    result = NULL;
    free(input);                        /* 释放输入缓冲 */
    input = NULL;
    return 0;
}

int func_memleak_10_y(void) {
    if (memleak_10y_task_run("payload", 32) != 0) {
        printf("[MAIN] task failed\n");
        return 1;
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_11_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define memleak_11n_SLOT_COUNT 4

/* ===== 第 5 跳 L5: 循环聚合 + 对返回缓冲做只读探测 ===== */
static int *memleak_11n_L5(void) {
    int *buf = memleak_11n_helper_entry();     /* 进入 helper 翻译单元 */
    int i;
    int acc = 0;

    for (i = 1; i <= 4; i++) {
        acc += i;
    }
    if (buf != NULL) {
        printf("[L5] acc=%d probe=%d\n", acc, buf[0]);
    }
    return buf;
}

/* ===== 第 4 跳 L4: 局部数组填充(不参与指针通路) ===== */
static int *memleak_11n_L4(void) {
    int tmp[4];
    int i;

    for (i = 0; i < 4; i++) {
        tmp[i] = (i + 2) * 3;
    }
    printf("[L4] tmp[3]=%d\n", tmp[3]);
    return memleak_11n_L5();
}

/* ===== 第 3 跳 L3: 指针别名, 只读转发 ===== */
static int *memleak_11n_L3(void) {
    int *p = memleak_11n_L4();
    int **alias = &p;

    if (alias != NULL && *alias != NULL) {
        printf("[L3] first=%d\n", (*alias)[0]);
    }
    return p;
}

/* ===== 第 2 跳 L2: 循环累加分支噪音 ===== */
static int *memleak_11n_L2(void) {
    int i;
    int acc = 0;

    for (i = 0; i < 3; i++) {
        acc += (i + 1) * 2;
    }
    if (acc > 0) {
        printf("[L2] acc=%d\n", acc);
    }
    return memleak_11n_L3();
}

/* ===== 第 1 跳 L1: 入口编排 + 空指针保护 ===== */
static int *memleak_11n_L1(void) {
    int *r = memleak_11n_L2();

    if (r == NULL) {
        printf("[L1] helper returned null\n");
    }
    return r;
}

int func_memleak_11_n(void) {
    printf("[MAIN] start 10-hop cross-file chain\n");

    int *slot = memleak_11n_L1();
    if (slot == NULL) {
        printf("[MAIN] alloc failed\n");
        return 1;
    }

    /* 只消费缓冲内容, 收尾未释放 slot, 堆内存泄漏 */
    printf("[MAIN] slot[0]=%d slot[%d]=%d\n",
           slot[0], memleak_11n_SLOT_COUNT - 1, slot[memleak_11n_SLOT_COUNT - 1]);

    return 0;
}  /* 不合规 */  /* MEMORY_LEAK_S: main 收尾 slot 仍未释放 */

/*************************************************************************************
函数名：func_memleak_11_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define memleak_11y_SLOT_COUNT 4

/* ===== 第 5 跳 L5: 循环聚合 + 对返回缓冲做只读探测 ===== */
static int *memleak_11y_L5(void) {
    int *buf = memleak_11y_helper_entry();
    int i;
    int acc = 0;

    for (i = 1; i <= 4; i++) {
        acc += i;
    }
    if (buf != NULL) {
        printf("[L5] acc=%d probe=%d\n", acc, buf[0]);
    }
    return buf;
}

/* ===== 第 4 跳 L4: 局部数组填充 ===== */
static int *memleak_11y_L4(void) {
    int tmp[4];
    int i;

    for (i = 0; i < 4; i++) {
        tmp[i] = (i + 2) * 3;
    }
    printf("[L4] tmp[3]=%d\n", tmp[3]);
    return memleak_11y_L5();
}

/* ===== 第 3 跳 L3: 指针别名, 只读转发 ===== */
static int *memleak_11y_L3(void) {
    int *p = memleak_11y_L4();
    int **alias = &p;

    if (alias != NULL && *alias != NULL) {
        printf("[L3] first=%d\n", (*alias)[0]);
    }
    return p;
}

/* ===== 第 2 跳 L2: 循环累加分支噪音 ===== */
static int *memleak_11y_L2(void) {
    int i;
    int acc = 0;

    for (i = 0; i < 3; i++) {
        acc += (i + 1) * 2;
    }
    if (acc > 0) {
        printf("[L2] acc=%d\n", acc);
    }
    return memleak_11y_L3();
}

/* ===== 第 1 跳 L1: 入口编排 + 空指针保护 ===== */
static int *memleak_11y_L1(void) {
    int *r = memleak_11y_L2();

    if (r == NULL) {
        printf("[L1] helper returned null\n");
    }
    return r;
}

int func_memleak_11_y(void) {
    printf("[MAIN] start 10-hop cross-file chain\n");

    int *slot = memleak_11y_L1();
    if (slot == NULL) {
        printf("[MAIN] alloc failed\n");
        return 1;
    }

    printf("[MAIN] slot[0]=%d slot[%d]=%d\n",
           slot[0], memleak_11y_SLOT_COUNT - 1, slot[memleak_11y_SLOT_COUNT - 1]);

    /* 修复: 消费完毕立即释放并置空, 杜绝内存泄漏 */
    free(slot);
    slot = NULL;

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_12_n
合规性：不合规
用例描述：MEMORY_LEAK_S case_012 bad
**************************************************************************************/
void memleak_12n_bind_block(char *p, char **alias);

/*
 * 条件重申请：p 在 flag 为真时被重新指向新块，
 * 原块的唯一句柄只剩别名 q（由 lib.c 的 bind_block 建立），
 * 函数返回前既未 free 也未把 q 交还，原块泄漏。
 */
int func_memleak_12_n(void) {
    static volatile int memleak_12n_flag_seed;
    int flag = memleak_12n_flag_seed;
    char *p = (char*)malloc(8);
    char *q = 0;

    if (!p) {
        return -1;
    }
    memleak_12n_bind_block(p, &q);
    if (flag) {
        p = (char*)malloc(16);
        if (!p) {
            return -1;
        }
        p[0] = 'n';
    }
    q[0] = 'o';
    return 0;
}  /* 不合规 */

/*************************************************************************************
函数名：func_memleak_12_y
合规性：合规
用例描述：MEMORY_LEAK_S case_012 good
**************************************************************************************/
char *memleak_12y_bind_alias(char *p, char **out);

/*
 * handle 与 slot 是同一块内存的两个名字。
 * mode 是常量 0，条件重申请分支不可达，因此不存在丢失旧块的情况；
 * 函数末尾统一通过别名 slot 释放，不存在泄漏。
 */
int func_memleak_12_y(void) {
    static volatile int memleak_12y_flag_seed;
    int flag = memleak_12y_flag_seed;
    char *slot = 0;
    char *handle = (char*)malloc(32);
    int mode = 0;

    if (!handle) {
        return -1;
    }
    memleak_12y_bind_alias(handle, &slot);
    if (mode) {
        handle = (char*)malloc(64);
        if (!handle) {
            return -1;
        }
        slot[0] = 'u';
    }
    handle[0] = (char)flag;
    free(slot);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_13_n
合规性：不合规
用例描述：MEMORY_LEAK_S case_013 bad
**************************************************************************************/
char *memleak_13n_load_payload(int n);

/*
 * 调用方取得库函数返回的堆块后只读取数据，函数结束前始终没有释放，
 * 该块在 consume 返回时泄漏。
 */
int func_memleak_13_n(void) {
    static volatile int memleak_13n_n_seed;
    int n = memleak_13n_n_seed;
    char *blob = memleak_13n_load_payload(n);

    if (!blob) {
        return -1;
    }
    blob[1] = 'z';
    return blob[0];
}  /* 不合规 */

/*************************************************************************************
函数名：func_memleak_13_y
合规性：合规
用例描述：MEMORY_LEAK_S case_013 good
**************************************************************************************/
char *memleak_13y_dup_handle(char *p);

/*
 * p 与 alias 指向同一块内存。
 * 两条返回路径都会释放：flag 为真时经别名 alias 释放，
 * 否则经原指针 p 释放。看似“某分支漏释放”，实则不存在泄漏。
 */
int func_memleak_13_y(void) {
    static volatile int memleak_13y_flag_seed;
    int flag = memleak_13y_flag_seed;
    char *p = (char*)malloc(24);
    char *alias = memleak_13y_dup_handle(p);

    if (!alias) {
        return -1;
    }
    alias[0] = 'a';
    if (flag) {
        free(alias);
        return 0;
    }
    free(p);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_14_n
合规性：不合规
用例描述：MEMORY_LEAK_S case_014 bad
**************************************************************************************/
char *memleak_14n_build_entry(int n);

/*
 * 调用方只使用返回值，旧块泄漏点位于 lib.c 的条件重申请处。
 */
int func_memleak_14_n(void) {
    char *e = memleak_14n_build_entry(16);

    if (!e) {
        return 1;
    }
    return e[1] == 'e' ? 0 : 2;
}  /* 不合规 */

/*************************************************************************************
函数名：func_memleak_14_y
合规性：合规
用例描述：MEMORY_LEAK_S case_014 good
**************************************************************************************/
void memleak_14y_dispose(char *p);

/*
 * 守卫 mode==0 时直接提前返回：后面“申请后走 free 路径”的代码不可达。
 * 当 mode!=0 时可以到达申请处，但两条出口都经别名释放。
 * 因此既没有不可达导致的误判，也不存在真正的泄漏。
 */
int func_memleak_14_y(void) {
    static volatile int memleak_14y_mode_seed;
    int mode = memleak_14y_mode_seed;
    char *p;
    char *alias;

    if (mode == 0) {
        return -1;
    }
    p = (char*)malloc(32);
    alias = p;
    if (!alias) {
        return -1;
    }
    alias[0] = 'c';
    if (mode > 8) {
        memleak_14y_dispose(alias);
        return 0;
    }
    memleak_14y_dispose(p);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_15_n
合规性：不合规
用例描述：MEMORY_LEAK_S case_015 bad
**************************************************************************************/
void memleak_15n_publish(char *p);
char *memleak_15n_reacquire(char *p, int grow);

/*
 * p 指向的块在 publish 后同时被全局别名 g_published 引用；
 * reacquire 在 grow 时用新块覆盖返回值，旧块只剩全局别名，
 * refresh 结束前没有任何 free，旧块泄漏。
 */
int func_memleak_15_n(void) {
    static volatile int memleak_15n_grow_seed;
    int grow = memleak_15n_grow_seed;
    char *p = (char*)malloc(32);

    if (!p) {
        return -1;
    }
    memleak_15n_publish(p);
    p = memleak_15n_reacquire(p, grow);
    if (!p) {
        return -1;
    }
    p[0] = 'r';
    return 0;
}  /* 不合规 */

/*************************************************************************************
函数名：func_memleak_15_y
合规性：合规
用例描述：MEMORY_LEAK_S case_015 good
**************************************************************************************/
int *memleak_15y_pool_slot(void);

/*
 * q 是指向静态缓冲区的别名，指向合法对象而非堆块，
 * 使用后无需（也无法）释放，不构成内存泄漏。
 */
int func_memleak_15_y(void) {
    static volatile int memleak_15y_i_seed;
    int i = memleak_15y_i_seed;
    int *q = memleak_15y_pool_slot();

    if (!q) {
        return -1;
    }
    q[0] = i;
    q[1] = i + 1;
    return q[0] + q[1];	/* 合规 */
}

/*************************************************************************************
函数名：func_memleak_16_n
合规性：不合规
用例描述：MEMORY_LEAK_S case_016 bad
**************************************************************************************/
void memleak_16n_accumulate(int n, char **keep);

/*
 * 调用方只保存首块别名，循环中被覆盖的中间块无人释放。
 */
int func_memleak_16_n(void) {
    char *first = 0;

    memleak_16n_accumulate(4, &first);
    if (!first) {
        return 0;
    }
    first[0] = 'k';
    return 0;
}

/*************************************************************************************
函数名：func_memleak_16_y
合规性：合规
用例描述：MEMORY_LEAK_S case_016 good
**************************************************************************************/
char *memleak_16y_share(char *p, char **out);

/*
 * alias 与 p 指向同一块内存。
 * if (0) 分支是常量不可达，不会发生重申请覆盖；
 * 两条真实返回路径分别经 alias、p 释放同一块，无泄漏。
 */
int func_memleak_16_y(void) {
    static volatile int memleak_16y_flag_seed;
    int flag = memleak_16y_flag_seed;
    char *p = (char*)malloc(32);
    char *alias = 0;

    if (!p) {
        return -1;
    }
    memleak_16y_share(p, &alias);
    if (0) {
        alias = (char*)malloc(64);
    }
    alias[0] = 'e';
    if (flag) {
        free(alias);
        return 0;
    }
    free(p);
    return 0;	/* 合规 */
}
