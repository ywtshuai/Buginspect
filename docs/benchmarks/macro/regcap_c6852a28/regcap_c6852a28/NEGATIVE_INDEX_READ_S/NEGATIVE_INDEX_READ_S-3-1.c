/*************************************************************************************
文件名：negative_index_read_1.c
规则号：SAGA NEGATIVE_INDEX_READ_S
规则描述：缓冲区向下溢出读取
级别：——
内容：NEGATIVE_INDEX_READ_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "NEGATIVE_INDEX_READ_S-3-3.h"

/*************************************************************************************
函数名：func_negir_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_1n_SIZE 8

/* 读取指定下标元素 */
static int negir_1n_fetch(const int *table, int idx) {
    return table[idx];  /* 不合规 */   /* NEGATIVE_INDEX_READ_S: 负下标读 */
}

int func_negir_1_n(void) {
    int table[negir_1n_SIZE];
    int pos = 2;
    int offset = 5;
    int index = pos - offset;           /* 变量下标来源: index = -3 */
    int i;

    for (i = 0; i < negir_1n_SIZE; i++) {
        table[i] = i * 10;
    }

    int v = negir_1n_fetch(table, index);

    printf("[MAIN] v=%d\n", v);

    return 0;
}

/*************************************************************************************
函数名：func_negir_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_1y_SIZE 8

/* 读取指定下标元素: 修复后校验下标范围 */
static int negir_1y_fetch(const int *table, int cap, int idx, int def) {
    if (idx < 0 || idx >= cap) {        /* 修复: 使用前校验下标 >= 0 */
        return def;
    }
    return table[idx];
}

int func_negir_1_y(void) {
    int table[negir_1y_SIZE];
    int pos = 2;
    int offset = 5;
    int index = pos - offset;           /* 变量下标来源: index = -3 */
    int i;

    for (i = 0; i < negir_1y_SIZE; i++) {
        table[i] = i * 10;
    }

    int v = negir_1y_fetch(table, negir_1y_SIZE, index, -1);

    printf("[MAIN] v=%d\n", v);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_2n_COUNT 10

int func_negir_2_n(void) {
    int *heap = (int *)malloc(negir_2n_COUNT * sizeof(int));
    if (heap == NULL) {
        return -1;
    }

    for (int i = 0; i < negir_2n_COUNT; i++) {
        heap[i] = i + 1;
    }

    /* 负常量下标 -1: 堆块向下越界读 */
    int v = heap[-1];  /* 不合规 */    /* NEGATIVE_INDEX_READ_S: 负下标读 */

    printf("[MAIN] v=%d\n", v);

    free(heap);
    return 0;
}

/*************************************************************************************
函数名：func_negir_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_2y_COUNT 10

int func_negir_2_y(void) {
    int *heap = (int *)malloc(negir_2y_COUNT * sizeof(int));
    if (heap == NULL) {
        return -1;
    }

    for (int i = 0; i < negir_2y_COUNT; i++) {
        heap[i] = i + 1;
    }

    /* 修复: 使用非负合法下标读取首元素 */
    int v = 0;
    if (0 >= 0 && 0 < negir_2y_COUNT) {
        v = heap[0];
    }

    printf("[MAIN] v=%d\n", v);

    free(heap);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_3n_ROWS 8

typedef struct {
    int data[negir_3n_ROWS];
    int count;
} negir_3n_Table;

int func_negir_3_n(void) {
    negir_3n_Table t;
    int i;

    for (i = 0; i < negir_3n_ROWS; i++) {
        t.data[i] = i * 3;
    }
    t.count = negir_3n_ROWS;

    /* 负常量下标 -2: 向下越界读 */
    int bad = t.data[-2];  /* 不合规 */  /* NEGATIVE_INDEX_READ_S: 负下标读 */

    printf("[MAIN] bad=%d\n", bad);

    return 0;
}

/*************************************************************************************
函数名：func_negir_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_3y_ROWS 8

typedef struct {
    int data[negir_3y_ROWS];
    int count;
} negir_3y_Table;

int func_negir_3_y(void) {
    negir_3y_Table t;
    int i;
    int idx = 0;                        /* 修复: 使用非负合法下标 */

    for (i = 0; i < negir_3y_ROWS; i++) {
        t.data[i] = i * 3;
    }
    t.count = negir_3y_ROWS;

    /* 修复: 读取前校验下标 >= 0 */
    int bad = -1;
    if (idx >= 0 && idx < negir_3y_ROWS) {
        bad = t.data[idx];
    }

    printf("[MAIN] bad=%d\n", bad);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_4n_LEN 10

int func_negir_4_n(void) {
    int arr[negir_4n_LEN];
    int cursor = 1;
    int rewind = 1;
    int i;

    for (i = 0; i < negir_4n_LEN; i++) {
        arr[i] = i * 7;
    }

    /* 3.14: 条件分支控制下标变为负值 */
    if (rewind) {
        cursor -= 5;                    /* cursor 变为 -4 */
    }

    int v = arr[cursor];  /* 不合规 */ /* NEGATIVE_INDEX_READ_S: 负下标读 */

    printf("[MAIN] v=%d\n", v);

    return 0;
}

/*************************************************************************************
函数名：func_negir_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_4y_LEN 10

int func_negir_4_y(void) {
    int arr[negir_4y_LEN];
    int cursor = 1;
    int rewind = 1;
    int i;

    for (i = 0; i < negir_4y_LEN; i++) {
        arr[i] = i * 7;
    }

    /* 条件分支仍可能把下标减为负 */
    if (rewind) {
        cursor -= 5;                    /* cursor 变为 -4 */
    }

    /* 修复: 读取前校验下标 >= 0, 负数下标则不读取 */
    int v = -1;
    if (cursor >= 0 && cursor < negir_4y_LEN) {
        v = arr[cursor];
    } else {
        printf("[MAIN] cursor %d out of range, skip read\n", cursor);
    }

    printf("[MAIN] v=%d\n", v);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_5n_CAP 12

/* 读取指定下标元素 */
static int negir_5n_load(const int *buf, int idx) {
    return buf[idx];  /* 不合规 */     /* NEGATIVE_INDEX_READ_S: 负下标读 */
}

int func_negir_5_n(void) {
    int buf[negir_5n_CAP];
    int i;

    for (i = 0; i < negir_5n_CAP; i++) {
        buf[i] = (i + 1) * 11;
    }

    int start = 0;
    int back = 6;
    int index = start - back;           /* 变量下标来源: index = -6 */

    int v = negir_5n_load(buf, index);

    printf("[MAIN] v=%d\n", v);

    return 0;
}

/*************************************************************************************
函数名：func_negir_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_5y_CAP 12

/* 读取指定下标元素: 修复后校验下标范围 */
static int negir_5y_load(const int *buf, int cap, int idx, int def) {
    if (idx < 0 || idx >= cap) {        /* 修复: 使用前校验下标 >= 0 */
        return def;
    }
    return buf[idx];
}

int func_negir_5_y(void) {
    int buf[negir_5y_CAP];
    int i;

    for (i = 0; i < negir_5y_CAP; i++) {
        buf[i] = (i + 1) * 11;
    }

    int start = 0;
    int back = 6;
    int index = start - back;           /* 变量下标来源: index = -6 */

    int v = negir_5y_load(buf, negir_5y_CAP, index, -1);

    printf("[MAIN] v=%d\n", v);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_6n_TAB 6

typedef struct {
    int cell[negir_6n_TAB];                      /* 有效索引 0..5 */
    int checksum;
} negir_6n_Bucket;

/* 读取"前一位": 负常量下标向下越界读 */
static int negir_6n_peek_prev(const negir_6n_Bucket *b) {
    return b->cell[-1];  /* 不合规 */  /* NEGATIVE_INDEX_READ_S: 负下标读 */
}

int func_negir_6_n(void) {
    negir_6n_Bucket b;
    int    i;
    int    prev;

    memset(&b, 0, sizeof(b));
    for (i = 0; i < negir_6n_TAB; i++) {
        b.cell[i] = (i + 1) * 7;
        b.checksum += b.cell[i];
    }

    prev = negir_6n_peek_prev(&b);

    printf("[MAIN] checksum=%d prev=%d cell0=%d\n", b.checksum, prev, b.cell[0]);

    return 0;
}

/*************************************************************************************
函数名：func_negir_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_6y_TAB 6

typedef struct {
    int cell[negir_6y_TAB];                      /* 有效索引 0..5 */
    int checksum;
} negir_6y_Bucket;

/* 读取首元素: 下标 0 合法 */
static int negir_6y_peek_prev(const negir_6y_Bucket *b) {
    int idx = 0;                        /* 修复: 使用非负合法下标 */
    if (idx < 0 || idx >= negir_6y_TAB) {        /* 修复: 使用前校验下标 >= 0 */
        return -1;
    }
    return b->cell[idx];
}

int func_negir_6_y(void) {
    negir_6y_Bucket b;
    int    i;
    int    first;

    memset(&b, 0, sizeof(b));
    for (i = 0; i < negir_6y_TAB; i++) {
        b.cell[i] = (i + 1) * 7;
        b.checksum += b.cell[i];
    }

    first = negir_6y_peek_prev(&b);

    printf("[MAIN] checksum=%d first=%d cell0=%d\n", b.checksum, first, b.cell[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_7n_N 8

/* 最内层: 以变量下标读取, 下标为负则向下越界 */
static int negir_7n_load_inner(const int *src, int idx) {
    return src[idx];  /* 不合规 */     /* NEGATIVE_INDEX_READ_S: 负变量下标读 */
}

/* 中间层: 建立只读别名指针后继续向下传递 */
static int negir_7n_load_outer(const int *src, int idx) {
    const int *alias = src;             /* 别名指针 */

    return negir_7n_load_inner(alias, idx);
}

int func_negir_7_n(void) {
    int *heap = (int *)malloc(negir_7n_N * sizeof(int));
    int  pos = 1;
    int  shift = 0;
    int  i;
    int  value;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < negir_7n_N; i++) {
        heap[i] = (i + 1) * 4;
    }

    /* 自旋循环让 shift 累加到使 pos - shift 为负 */
    while (shift < 6) {
        shift++;
    }

    value = negir_7n_load_outer(heap, pos - shift);  /* 下标 = 1 - 6 = -5 */

    printf("[MAIN] value=%d heap0=%d\n", value, heap[0]);

    free(heap);
    return 0;
}

/*************************************************************************************
函数名：func_negir_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_7y_N 8

/* 最内层: 以变量下标读取, 修复后校验下标范围 */
static int negir_7y_load_inner(const int *src, int n, int idx, int def) {
    if (idx < 0 || idx >= n) {          /* 修复: 使用前校验下标 >= 0 */
        return def;
    }
    return src[idx];
}

/* 中间层: 建立只读别名指针后继续向下传递 */
static int negir_7y_load_outer(const int *src, int n, int idx, int def) {
    const int *alias = src;             /* 别名指针 */

    return negir_7y_load_inner(alias, n, idx, def);
}

int func_negir_7_y(void) {
    int *heap = (int *)malloc(negir_7y_N * sizeof(int));
    int  pos = 1;
    int  shift = 0;
    int  i;
    int  value;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < negir_7y_N; i++) {
        heap[i] = (i + 1) * 4;
    }

    /* 自旋循环让 shift 累加到使 pos - shift 为负 */
    while (shift < 6) {
        shift++;
    }

    value = negir_7y_load_outer(heap, negir_7y_N, pos - shift, -1);  /* 负下标被函数拒绝 */

    printf("[MAIN] value=%d heap0=%d\n", value, heap[0]);

    free(heap);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_8n_ROWS 3
#define negir_8n_COLS 4

/* 累加"第 -1 行": 行下标为负, 向下越界读 */
static int negir_8n_sum_above(const int (*grid)[negir_8n_COLS]) {
    int total = 0;
    int c;

    for (c = 0; c < negir_8n_COLS; c++) {
        total += grid[-1][c];  /* 不合规 */  /* NEGATIVE_INDEX_READ_S: 负行下标读 */
    }
    return total;
}

int func_negir_8_n(void) {
    int grid[negir_8n_ROWS][negir_8n_COLS];
    int i;
    int j;
    int total;

    for (i = 0; i < negir_8n_ROWS; i++) {
        for (j = 0; j < negir_8n_COLS; j++) {
            grid[i][j] = i * negir_8n_COLS + j;
        }
    }

    total = negir_8n_sum_above(grid);

    printf("[MAIN] total=%d grid00=%d\n", total, grid[0][0]);

    return 0;
}

/*************************************************************************************
函数名：func_negir_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_8y_ROWS 3
#define negir_8y_COLS 4

/* 累加首行: 行下标 0 合法 */
static int negir_8y_sum_above(const int (*grid)[negir_8y_COLS]) {
    int total = 0;
    int r = 0;                          /* 修复: 使用非负合法行下标 */
    int c;

    if (r < 0 || r >= negir_8y_ROWS) {           /* 修复: 使用前校验下标 >= 0 */
        return total;
    }
    for (c = 0; c < negir_8y_COLS; c++) {
        total += grid[r][c];
    }
    return total;
}

int func_negir_8_y(void) {
    int grid[negir_8y_ROWS][negir_8y_COLS];
    int i;
    int j;
    int total;

    for (i = 0; i < negir_8y_ROWS; i++) {
        for (j = 0; j < negir_8y_COLS; j++) {
            grid[i][j] = i * negir_8y_COLS + j;
        }
    }

    total = negir_8y_sum_above(grid);

    printf("[MAIN] total=%d grid00=%d\n", total, grid[0][0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_9n_N 7

static int negir_9n_g_seq[negir_9n_N];

/* 构建全局数组 */
static void negir_9n_build(void) {
    int i;

    for (i = 0; i < negir_9n_N; i++) {
        negir_9n_g_seq[i] = (i + 1) * 2;
    }
}

/* 逆序校验: 循环结束后 i == -1, 以其为下标读取越界元素 */
static int negir_9n_verify(void) {
    int sum = 0;
    int i;

    for (i = negir_9n_N - 1; i >= 0; i--) {
        sum += negir_9n_g_seq[i];
    }

    /* i 已为 -1, 以负下标继续读取, 向下越界 */
    sum += negir_9n_g_seq[i];  /* 不合规 */      /* NEGATIVE_INDEX_READ_S: i==-1 负下标读 */

    return sum;
}

int func_negir_9_n(void) {
    int sum;

    negir_9n_build();
    sum = negir_9n_verify();

    printf("[MAIN] sum=%d seq0=%d\n", sum, negir_9n_g_seq[0]);

    return 0;
}

/*************************************************************************************
函数名：func_negir_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_9y_N 7

static int negir_9y_g_seq[negir_9y_N];

/* 构建全局数组 */
static void negir_9y_build(void) {
    int i;

    for (i = 0; i < negir_9y_N; i++) {
        negir_9y_g_seq[i] = (i + 1) * 2;
    }
}

/* 逆序校验: 循环结束后 i == -1, 以校验过的下标读取 */
static int negir_9y_verify(void) {
    int sum = 0;
    int i;

    for (i = negir_9y_N - 1; i >= 0; i--) {
        sum += negir_9y_g_seq[i];
    }

    /* 修复: i 已为 -1, 校验下标 >= 0 后才读取 */
    if (i >= 0 && i < negir_9y_N) {
        sum += negir_9y_g_seq[i];
    } else {
        printf("[MAIN] index %d invalid after loop, skip read\n", i);
    }

    return sum;
}

int func_negir_9_y(void) {
    int sum;

    negir_9y_build();
    sum = negir_9y_verify();

    printf("[MAIN] sum=%d seq0=%d\n", sum, negir_9y_g_seq[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negir_10n_CNT 5

typedef struct {
    int id;
    int score;
} negir_10n_Record;

/* 读取指定记录分值: 正下标经分支回退为负值 */
static int negir_10n_read_at(const negir_10n_Record *recs, int idx) {
    if (idx > 0) {
        idx -= negir_10n_CNT;                     /* 条件分支把下标压到负值 */
    }
    return recs[idx].score;  /* 不合规 */  /* NEGATIVE_INDEX_READ_S: 负下标读 */
}

int func_negir_10_n(void) {
    negir_10n_Record *recs = (negir_10n_Record *)malloc(negir_10n_CNT * sizeof(negir_10n_Record));
    int     total = 0;
    int     i;

    if (recs == NULL) {
        return -1;
    }

    memset(recs, 0, negir_10n_CNT * sizeof(negir_10n_Record));
    for (i = 0; i < negir_10n_CNT; i++) {
        recs[i].id = i;
        recs[i].score = (i + 1) * 9;
    }

    /* 遍历中传入递增下标, 非零下标在函数内被回退为负 */
    for (i = 0; i < negir_10n_CNT; i++) {
        total += negir_10n_read_at(recs, i);
    }

    printf("[MAIN] total=%d id0=%d\n", total, recs[0].id);

    free(recs);
    return 0;
}

/*************************************************************************************
函数名：func_negir_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negir_10y_CNT 5

typedef struct {
    int id;
    int score;
} negir_10y_Record;

/* 读取指定记录分值: 下标越界时钳制到合法范围 */
static int negir_10y_read_at(const negir_10y_Record *recs, int idx) {
    if (idx < 0) {
        idx = 0;                        /* 修复: 钳制到最小合法下标 */
    }
    if (idx >= negir_10y_CNT) {
        idx = negir_10y_CNT - 1;
    }
    return recs[idx].score;             /* 修复: idx 合法, 不向下越界 */
}

int func_negir_10_y(void) {
    negir_10y_Record *recs = (negir_10y_Record *)malloc(negir_10y_CNT * sizeof(negir_10y_Record));
    int     total = 0;
    int     i;

    if (recs == NULL) {
        return -1;
    }

    memset(recs, 0, negir_10y_CNT * sizeof(negir_10y_Record));
    for (i = 0; i < negir_10y_CNT; i++) {
        recs[i].id = i;
        recs[i].score = (i + 1) * 9;
    }

    for (i = 0; i < negir_10y_CNT; i++) {
        total += negir_10y_read_at(recs, i);
    }

    printf("[MAIN] total=%d id0=%d\n", total, recs[0].id);

    free(recs);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negir_11_n
合规性：不合规
用例描述：case_011: 缓冲区向下溢出(读) —— 跨文件 10 跳调用链产生的负下标
**************************************************************************************/
#define negir_11n_CAP 10

/* 中间层使用的结构体: 仅用于制造真实数据操作 */
struct negir_11n_packet {
    int seq;
    int len;
};

/* ---- 第 5 跳: 条件分支, 随后跨文件调用 helper_entry ---- */
static int negir_11n_L5(int n) {
    int flag = 0;

    if (n > 0) {
        flag = 1;
    }
    printf("[L5] flag=%d n=%d\n", flag, n);

    return negir_11n_helper_entry(n);
}

/* ---- 第 4 跳: 循环累加噪音, 累加值不参与返回值 ---- */
static int negir_11n_L4(int n) {
    int i;
    int sum = 0;

    for (i = 0; i < 4; i++) {
        sum += i;
    }
    printf("[L4] sum=%d n=%d\n", sum, n);

    return negir_11n_L5(n);
}

/* ---- 第 3 跳: 数组填充并读出, 返回值仍直接用 n ---- */
static int negir_11n_L3(int n) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i * 2;
    }
    printf("[L3] tmp[2]=%d n=%d\n", tmp[2], n);

    return negir_11n_L4(n);
}

/* ---- 第 2 跳: 结构体读写, n 不经结构体往返 ---- */
static int negir_11n_L2(int n) {
    struct negir_11n_packet pk;

    pk.seq = n;
    pk.len = n * 2;
    printf("[L2] seq=%d len=%d\n", pk.seq, pk.len);

    return negir_11n_L3(n);
}

/* ---- 第 1 跳: 指针别名只读解引用 + 独立条件分支 ---- */
static int negir_11n_L1(int n) {
    const int *p = &n;
    int marker = 0;

    if (marker == 0) {
        marker = 1;
    }
    printf("[L1] marker=%d probe=%d\n", marker, *p);

    return negir_11n_L2(n);
}

int func_negir_11_n(void) {
    int arr[negir_11n_CAP];
    int i;
    int idx;
    int v;

    /* 正常填充并读用一次, 避免无用变量告警 */
    for (i = 0; i < negir_11n_CAP; i++) {
        arr[i] = i + 1;
    }
    printf("[case_011] arr[0]=%d arr[9]=%d\n", arr[0], arr[negir_11n_CAP - 1]);

    /* ==== SINK: 跨文件 10 跳链回传的负下标直接作下标读取 ==== */
    idx = negir_11n_L1(9);            /* 10 跳后返回 -1, 为负下标 */
    v = arr[idx];  /* 不合规 */  /* NEGATIVE_INDEX_READ_S: 负下标读 int[10] */
    /* ==== END SINK ==== */

    printf("[case_011] v=%d\n", v);
    return 0;
}

/*************************************************************************************
函数名：func_negir_11_y
合规性：合规
用例描述：case_011 合规样例: 同样跨文件 10 跳调用链, 链尾把下标约束在有效范围内
**************************************************************************************/
#define negir_11y_CAP 10

/* 中间层使用的结构体: 仅用于制造真实数据操作 */
struct negir_11y_packet {
    int seq;
    int len;
};

/* ---- 第 5 跳: 条件分支, 随后跨文件调用 helper_entry ---- */
static int negir_11y_L5(int n) {
    int flag = 0;

    if (n > 0) {
        flag = 1;
    }
    printf("[L5] flag=%d n=%d\n", flag, n);

    return negir_11y_helper_entry(n);
}

/* ---- 第 4 跳: 循环累加噪音, 累加值不参与返回值 ---- */
static int negir_11y_L4(int n) {
    int i;
    int sum = 0;

    for (i = 0; i < 4; i++) {
        sum += i;
    }
    printf("[L4] sum=%d n=%d\n", sum, n);

    return negir_11y_L5(n);
}

/* ---- 第 3 跳: 数组填充并读出, 返回值仍直接用 n ---- */
static int negir_11y_L3(int n) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i * 2;
    }
    printf("[L3] tmp[2]=%d n=%d\n", tmp[2], n);

    return negir_11y_L4(n);
}

/* ---- 第 2 跳: 结构体读写, n 不经结构体往返 ---- */
static int negir_11y_L2(int n) {
    struct negir_11y_packet pk;

    pk.seq = n;
    pk.len = n * 2;
    printf("[L2] seq=%d len=%d\n", pk.seq, pk.len);

    return negir_11y_L3(n);
}

/* ---- 第 1 跳: 指针别名只读解引用 + 独立条件分支 ---- */
static int negir_11y_L1(int n) {
    const int *p = &n;
    int marker = 0;

    if (marker == 0) {
        marker = 1;
    }
    printf("[L1] marker=%d probe=%d\n", marker, *p);

    return negir_11y_L2(n);
}

int func_negir_11_y(void) {
    int arr[negir_11y_CAP];
    int i;
    int idx;
    int v;

    for (i = 0; i < negir_11y_CAP; i++) {
        arr[i] = i + 1;
    }
    printf("[case_011] arr[0]=%d arr[9]=%d\n", arr[0], arr[negir_11y_CAP - 1]);

    /* 合规: 链尾已把下标约束为非负且在 0..9 内 (返回 9) */
    idx = negir_11y_L1(9);
    v = arr[idx];

    printf("[case_011] v=%d\n", v);
    return 0;	/* 合规 */
}
