/*************************************************************************************
文件名：negative_index_write_1.c
规则号：SAGA NEGATIVE_INDEX_WRITE_S
规则描述：缓冲区向下溢出写入
级别：——
内容：NEGATIVE_INDEX_WRITE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "NEGATIVE_INDEX_WRITE_S-3-3.h"

/*************************************************************************************
函数名：func_negiw_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_1n_SIZE 8

int func_negiw_1_n(void) {
    int data[negiw_1n_SIZE];
    int i;

    for (i = 0; i < negiw_1n_SIZE; i++) {
        data[i] = i;
    }

    /* 负常量下标 -1: 向下越界写 */
    data[-1] = 99;  /* 不合规 */       /* NEGATIVE_INDEX_WRITE_S: 负下标写 */

    printf("[MAIN] data[0]=%d\n", data[0]);

    return 0;
}

/*************************************************************************************
函数名：func_negiw_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_1y_SIZE 8

/* 修复: 安全写入, 负下标或越界下标被拒绝 */
static int negiw_1y_store(int *data, int idx, int value) {
    if (idx < 0 || idx >= negiw_1y_SIZE) {       /* 修复: 使用前校验下标 >= 0 */
        return -1;
    }
    data[idx] = value;
    return 0;
}

int func_negiw_1_y(void) {
    int data[negiw_1y_SIZE];
    int i;

    for (i = 0; i < negiw_1y_SIZE; i++) {
        data[i] = i;
    }

    /* 修复: 以合法非负下标写入 */
    if (negiw_1y_store(data, 0, 99) != 0) {
        return -1;
    }

    printf("[MAIN] data[0]=%d\n", data[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_2n_LEN 6

int func_negiw_2_n(void) {
    int buf[negiw_2n_LEN];
    int cursor = 0;
    int back = 1;
    int i;

    for (i = 0; i < negiw_2n_LEN; i++) {
        buf[i] = i;
    }

    /* 3.14: 条件分支控制下标变为负值 */
    if (back) {
        cursor -= 2;                    /* cursor 变为 -2 */
    }

    buf[cursor] = 77;  /* 不合规 */    /* NEGATIVE_INDEX_WRITE_S: 负下标写 */

    printf("[MAIN] buf[0]=%d\n", buf[0]);

    return 0;
}

/*************************************************************************************
函数名：func_negiw_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_2y_LEN 6

int func_negiw_2_y(void) {
    int buf[negiw_2y_LEN];
    int cursor = 0;
    int back = 1;
    int i;

    for (i = 0; i < negiw_2y_LEN; i++) {
        buf[i] = i;
    }

    /* 条件分支仍可能把下标减为负 */
    if (back) {
        cursor -= 2;                    /* cursor 变为 -2 */
    }

    /* 修复: 写入前校验下标 >= 0, 负数下标则拒绝写入 */
    if (cursor < 0 || cursor >= negiw_2y_LEN) {
        printf("[MAIN] cursor %d out of range, skip write\n", cursor);
    } else {
        buf[cursor] = 77;
    }

    printf("[MAIN] buf[0]=%d\n", buf[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_3n_N 6

int func_negiw_3_n(void) {
    int arr[negiw_3n_N];
    int i;

    for (i = 0; i < negiw_3n_N; i++) {
        arr[i] = 0;
    }

    /* 逆序循环: i 从 N-1 递减到 -1 */
    for (i = negiw_3n_N - 1; i >= 0; i--) {
        arr[i] = i;
    }
    /* 循环结束后 i == -1, 越界写 */
    arr[i] = 100;  /* 不合规 */        /* NEGATIVE_INDEX_WRITE_S: i==-1 负下标写 */

    printf("[MAIN] arr[0]=%d\n", arr[0]);

    return 0;
}

/*************************************************************************************
函数名：func_negiw_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_3y_N 6

int func_negiw_3_y(void) {
    int arr[negiw_3y_N];
    int i;

    for (i = 0; i < negiw_3y_N; i++) {
        arr[i] = 0;
    }

    /* 逆序循环: i 从 N-1 递减到 -1 */
    for (i = negiw_3y_N - 1; i >= 0; i--) {
        arr[i] = i;
    }

    /* 修复: 循环结束后 i == -1, 校验下标 >= 0 后才写入 */
    if (i >= 0 && i < negiw_3y_N) {
        arr[i] = 100;
    } else {
        printf("[MAIN] index %d invalid after loop, skip write\n", i);
    }

    printf("[MAIN] arr[0]=%d\n", arr[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_4n_COUNT 12

int func_negiw_4_n(void) {
    int *heap = (int *)malloc(negiw_4n_COUNT * sizeof(int));
    if (heap == NULL) {
        return -1;
    }

    for (int i = 0; i < negiw_4n_COUNT; i++) {
        heap[i] = i;
    }

    int offset = 3;
    int idx = 0 - offset;               /* 变量下标来源: idx = -3 */

    heap[idx] = 55;  /* 不合规 */      /* NEGATIVE_INDEX_WRITE_S: 负变量下标写 */

    printf("[MAIN] heap[0]=%d\n", heap[0]);

    free(heap);
    return 0;
}

/*************************************************************************************
函数名：func_negiw_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_4y_COUNT 12

int func_negiw_4_y(void) {
    int *heap = (int *)malloc(negiw_4y_COUNT * sizeof(int));
    if (heap == NULL) {
        return -1;
    }

    for (int i = 0; i < negiw_4y_COUNT; i++) {
        heap[i] = i;
    }

    int offset = 3;
    int idx = 0 - offset;               /* 变量下标来源: idx = -3 */

    /* 修复: 使用前校验下标 >= 0 */
    if (idx < 0 || idx >= negiw_4y_COUNT) {
        printf("[MAIN] idx %d out of range, skip write\n", idx);
    } else {
        heap[idx] = 55;
    }

    printf("[MAIN] heap[0]=%d\n", heap[0]);

    free(heap);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_5n_CAP 10

/* 写入指定下标位置 */
static void negiw_5n_store(int *buf, int idx, int val) {
    buf[idx] = val;  /* 不合规 */      /* NEGATIVE_INDEX_WRITE_S: 负下标写 */
}

int func_negiw_5_n(void) {
    int buf[negiw_5n_CAP];
    int i;

    for (i = 0; i < negiw_5n_CAP; i++) {
        buf[i] = 0;
    }

    negiw_5n_store(buf, -4, 888);

    printf("[MAIN] buf[0]=%d\n", buf[0]);

    return 0;
}

/*************************************************************************************
函数名：func_negiw_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_5y_CAP 10

/* 写入指定下标位置: 修复后校验下标范围 */
static void negiw_5y_store(int *buf, int cap, int idx, int val) {
    if (idx < 0 || idx >= cap) {        /* 修复: 使用前校验下标 >= 0 */
        return;
    }
    buf[idx] = val;
}

int func_negiw_5_y(void) {
    int buf[negiw_5y_CAP];
    int i;

    for (i = 0; i < negiw_5y_CAP; i++) {
        buf[i] = 0;
    }

    negiw_5y_store(buf, negiw_5y_CAP, -4, 888);           /* 负下标被函数拒绝 */

    printf("[MAIN] buf[0]=%d\n", buf[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_6n_SLOTS 6

typedef struct {
    int data[negiw_6n_SLOTS];                    /* 有效索引 0..5 */
    int written;
} negiw_6n_Frame;

/* 在"哨兵位"写入: 负常量下标向下越界写 */
static void negiw_6n_mark_sentinel(negiw_6n_Frame *f, int value) {
    f->data[-1] = value;  /* 不合规 */ /* NEGATIVE_INDEX_WRITE_S: 负下标写 */
    f->written++;
}

int func_negiw_6_n(void) {
    negiw_6n_Frame f;
    int   i;

    memset(&f, 0, sizeof(f));
    for (i = 0; i < negiw_6n_SLOTS; i++) {
        f.data[i] = i;
    }

    negiw_6n_mark_sentinel(&f, 77);

    printf("[MAIN] written=%d data0=%d\n", f.written, f.data[0]);

    return 0;
}

/*************************************************************************************
函数名：func_negiw_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_6y_SLOTS 6

typedef struct {
    int data[negiw_6y_SLOTS];                    /* 有效索引 0..5 */
    int written;
} negiw_6y_Frame;

/* 在首槽位写入标记: 下标 0 合法 */
static void negiw_6y_mark_sentinel(negiw_6y_Frame *f, int value) {
    int idx = 0;                        /* 修复: 使用非负合法下标 */
    if (idx >= 0 && idx < negiw_6y_SLOTS) {      /* 修复: 使用前校验下标 >= 0 */
        f->data[idx] = value;
    }
    f->written++;
}

int func_negiw_6_y(void) {
    negiw_6y_Frame f;
    int   i;

    memset(&f, 0, sizeof(f));
    for (i = 0; i < negiw_6y_SLOTS; i++) {
        f.data[i] = i;
    }

    negiw_6y_mark_sentinel(&f, 77);

    printf("[MAIN] written=%d data0=%d\n", f.written, f.data[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_7n_N 8

/* 最内层: 以变量下标写入, 下标为负则向下越界 */
static void negiw_7n_store_inner(int *dst, int idx, int value) {
    dst[idx] = value;  /* 不合规 */    /* NEGATIVE_INDEX_WRITE_S: 负变量下标写 */
}

/* 中间层: 建立别名指针后继续向下传递 */
static void negiw_7n_store_outer(int *dst, int idx, int value) {
    int *alias = dst;                   /* 别名指针 */

    negiw_7n_store_inner(alias, idx, value);
}

int func_negiw_7_n(void) {
    int *heap = (int *)malloc(negiw_7n_N * sizeof(int));
    int  pos = 2;
    int  back = 9;
    int  index = pos - back;            /* index = -7, 向下越界 */
    int  i;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < negiw_7n_N; i++) {
        heap[i] = i;
    }

    negiw_7n_store_outer(heap, index, 55);

    printf("[MAIN] heap0=%d index=%d\n", heap[0], index);

    free(heap);
    return 0;
}

/*************************************************************************************
函数名：func_negiw_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_7y_N 8

/* 最内层: 以变量下标写入, 修复后校验下标范围 */
static void negiw_7y_store_inner(int *dst, int n, int idx, int value) {
    if (idx < 0 || idx >= n) {          /* 修复: 使用前校验下标 >= 0 */
        return;
    }
    dst[idx] = value;
}

/* 中间层: 建立别名指针后继续向下传递 */
static void negiw_7y_store_outer(int *dst, int n, int idx, int value) {
    int *alias = dst;                   /* 别名指针 */

    negiw_7y_store_inner(alias, n, idx, value);
}

int func_negiw_7_y(void) {
    int *heap = (int *)malloc(negiw_7y_N * sizeof(int));
    int  pos = 2;
    int  back = 9;
    int  index = pos - back;            /* index = -7 */
    int  i;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < negiw_7y_N; i++) {
        heap[i] = i;
    }

    negiw_7y_store_outer(heap, negiw_7y_N, index, 55);    /* 负下标被函数拒绝 */

    printf("[MAIN] heap0=%d index=%d\n", heap[0], index);

    free(heap);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_8n_ROWS 3
#define negiw_8n_COLS 4

/* 向"第 -1 行"写入: 行下标为负, 向下越界 */
static void negiw_8n_write_above(int (*grid)[negiw_8n_COLS], int value) {
    int c;

    for (c = 0; c < negiw_8n_COLS; c++) {
        grid[-1][c] = value;  /* 不合规 */  /* NEGATIVE_INDEX_WRITE_S: 负行下标写 */
    }
}

int func_negiw_8_n(void) {
    int grid[negiw_8n_ROWS][negiw_8n_COLS];
    int i;
    int j;

    for (i = 0; i < negiw_8n_ROWS; i++) {
        for (j = 0; j < negiw_8n_COLS; j++) {
            grid[i][j] = i * negiw_8n_COLS + j;
        }
    }

    negiw_8n_write_above(grid, 9);

    printf("[MAIN] grid00=%d grid23=%d\n", grid[0][0], grid[negiw_8n_ROWS - 1][negiw_8n_COLS - 1]);

    return 0;
}

/*************************************************************************************
函数名：func_negiw_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_8y_ROWS 3
#define negiw_8y_COLS 4

/* 向首行写入: 行下标 0 合法 */
static void negiw_8y_write_above(int (*grid)[negiw_8y_COLS], int value) {
    int r = 0;                          /* 修复: 使用非负合法行下标 */
    int c;

    if (r < 0 || r >= negiw_8y_ROWS) {           /* 修复: 使用前校验下标 >= 0 */
        return;
    }
    for (c = 0; c < negiw_8y_COLS; c++) {
        grid[r][c] = value;
    }
}

int func_negiw_8_y(void) {
    int grid[negiw_8y_ROWS][negiw_8y_COLS];
    int i;
    int j;

    for (i = 0; i < negiw_8y_ROWS; i++) {
        for (j = 0; j < negiw_8y_COLS; j++) {
            grid[i][j] = i * negiw_8y_COLS + j;
        }
    }

    negiw_8y_write_above(grid, 9);

    printf("[MAIN] grid00=%d grid23=%d\n", grid[0][0], grid[negiw_8y_ROWS - 1][negiw_8y_COLS - 1]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_9n_N 7

/* 初始化并做嵌套累加, 之后以越界负下标写入 */
static int negiw_9n_recount(int *buf) {
    int i;
    int j;

    for (i = 0; i < negiw_9n_N; i++) {
        buf[i] = (i + 1) * 3;
    }

    /* 外层逆序 + 内层正序: 外层结束后 i == -1 */
    for (i = negiw_9n_N - 1; i >= 0; i--) {
        for (j = 0; j < 2; j++) {
            buf[i] += j;
        }
    }

    /* i 已为 -1, 以负下标继续写入, 向下越界 */
    buf[i] = 99;  /* 不合规 */         /* NEGATIVE_INDEX_WRITE_S: i==-1 负下标写 */

    return i;
}

int func_negiw_9_n(void) {
    int buf[negiw_9n_N];
    int last;

    last = negiw_9n_recount(buf);

    printf("[MAIN] last=%d buf0=%d\n", last, buf[0]);

    return 0;
}

/*************************************************************************************
函数名：func_negiw_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_9y_N 7

/* 初始化并做嵌套累加, 之后以校验过的下标写入 */
static int negiw_9y_recount(int *buf) {
    int i;
    int j;

    for (i = 0; i < negiw_9y_N; i++) {
        buf[i] = (i + 1) * 3;
    }

    /* 外层逆序 + 内层正序: 外层结束后 i == -1 */
    for (i = negiw_9y_N - 1; i >= 0; i--) {
        for (j = 0; j < 2; j++) {
            buf[i] += j;
        }
    }

    /* 修复: i 已为 -1, 校验下标 >= 0 后才写入 */
    if (i >= 0 && i < negiw_9y_N) {
        buf[i] = 99;
    } else {
        printf("[MAIN] index %d invalid after loops, skip write\n", i);
    }

    return i;
}

int func_negiw_9_y(void) {
    int buf[negiw_9y_N];
    int last;

    last = negiw_9y_recount(buf);

    printf("[MAIN] last=%d buf0=%d\n", last, buf[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define negiw_10n_CNT 5

typedef struct {
    int id;
    int hits;
} negiw_10n_Cell;

/* 按下标写入命中计数: 下标经分支回退为负 */
static void negiw_10n_touch(negiw_10n_Cell *cells, int idx) {
    if (idx >= 0) {
        idx -= negiw_10n_CNT;                     /* 条件分支把下标压到负值 */
    }
    cells[idx].hits = idx;  /* 不合规 */  /* NEGATIVE_INDEX_WRITE_S: 负下标写(纯写) */
}

int func_negiw_10_n(void) {
    negiw_10n_Cell *cells = (negiw_10n_Cell *)malloc(negiw_10n_CNT * sizeof(negiw_10n_Cell));
    int   i;

    if (cells == NULL) {
        return -1;
    }

    memset(cells, 0, negiw_10n_CNT * sizeof(negiw_10n_Cell));
    for (i = 0; i < negiw_10n_CNT; i++) {
        cells[i].id = i;
    }

    negiw_10n_touch(cells, 1);                    /* 触发分支, idx 变负 */

    printf("[MAIN] cell0 hits=%d id0=%d\n", cells[0].hits, cells[0].id);

    free(cells);
    return 0;
}

/*************************************************************************************
函数名：func_negiw_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define negiw_10y_CNT 5

typedef struct {
    int id;
    int hits;
} negiw_10y_Cell;

/* 按下标写入命中计数: 下标越界时钳制到合法范围 */
static void negiw_10y_touch(negiw_10y_Cell *cells, int idx) {
    if (idx < 0) {
        idx = 0;                        /* 修复: 钳制到最小合法下标 */
    }
    if (idx >= negiw_10y_CNT) {
        idx = negiw_10y_CNT - 1;
    }
    cells[idx].hits++;                  /* 修复: idx 合法, 不向下越界 */
}

int func_negiw_10_y(void) {
    negiw_10y_Cell *cells = (negiw_10y_Cell *)malloc(negiw_10y_CNT * sizeof(negiw_10y_Cell));
    int   i;

    if (cells == NULL) {
        return -1;
    }

    memset(cells, 0, negiw_10y_CNT * sizeof(negiw_10y_Cell));
    for (i = 0; i < negiw_10y_CNT; i++) {
        cells[i].id = i;
    }

    negiw_10y_touch(cells, 1);

    printf("[MAIN] cell0 hits=%d id0=%d\n", cells[0].hits, cells[0].id);

    free(cells);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_negiw_11_n
合规性：不合规
用例描述：case_011: 缓冲区向下溢出(写) —— 跨文件 10 跳调用链产生的负下标
**************************************************************************************/
#define negiw_11n_CAP 10

/* 中间层使用的结构体: 仅用于制造真实数据操作 */
struct negiw_11n_packet {
    int seq;
    int len;
};

/* ---- 第 5 跳: 条件分支, 随后跨文件调用 helper_entry ---- */
static int negiw_11n_L5(int n) {
    int flag = 0;

    if (n > 0) {
        flag = 1;
    }
    printf("[L5] flag=%d n=%d\n", flag, n);

    return negiw_11n_helper_entry(n);
}

/* ---- 第 4 跳: 循环累加噪音, 累加值不参与返回值 ---- */
static int negiw_11n_L4(int n) {
    int i;
    int sum = 0;

    for (i = 0; i < 4; i++) {
        sum += i;
    }
    printf("[L4] sum=%d n=%d\n", sum, n);

    return negiw_11n_L5(n);
}

/* ---- 第 3 跳: 数组填充并读出, 返回值仍直接用 n ---- */
static int negiw_11n_L3(int n) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i * 2;
    }
    printf("[L3] tmp[2]=%d n=%d\n", tmp[2], n);

    return negiw_11n_L4(n);
}

/* ---- 第 2 跳: 结构体读写, n 不经结构体往返 ---- */
static int negiw_11n_L2(int n) {
    struct negiw_11n_packet pk;

    pk.seq = n;
    pk.len = n * 2;
    printf("[L2] seq=%d len=%d\n", pk.seq, pk.len);

    return negiw_11n_L3(n);
}

/* ---- 第 1 跳: 指针别名只读解引用 + 独立条件分支 ---- */
static int negiw_11n_L1(int n) {
    const int *p = &n;
    int marker = 0;

    if (marker == 0) {
        marker = 1;
    }
    printf("[L1] marker=%d probe=%d\n", marker, *p);

    return negiw_11n_L2(n);
}

int func_negiw_11_n(void) {
    int arr[negiw_11n_CAP];
    int i;
    int idx;

    /* 正常填充并读用一次, 避免无用变量告警 */
    for (i = 0; i < negiw_11n_CAP; i++) {
        arr[i] = i + 1;
    }
    printf("[case_011] arr[0]=%d arr[9]=%d\n", arr[0], arr[negiw_11n_CAP - 1]);

    /* ==== SINK: 跨文件 10 跳链回传的负下标直接作下标写入 ==== */
    idx = negiw_11n_L1(9);            /* 10 跳后返回 -1, 为负下标 */
    arr[idx] = 7;  /* 不合规 */  /* NEGATIVE_INDEX_WRITE_S: 负下标写 int[10] */
    /* ==== END SINK ==== */

    printf("[case_011] arr[5]=%d\n", arr[5]);
    return 0;
}

/*************************************************************************************
函数名：func_negiw_11_y
合规性：合规
用例描述：case_011 合规样例: 同样跨文件 10 跳调用链, 链尾把下标约束在有效范围内
**************************************************************************************/
#define negiw_11y_CAP 10

/* 中间层使用的结构体: 仅用于制造真实数据操作 */
struct negiw_11y_packet {
    int seq;
    int len;
};

/* ---- 第 5 跳: 条件分支, 随后跨文件调用 helper_entry ---- */
static int negiw_11y_L5(int n) {
    int flag = 0;

    if (n > 0) {
        flag = 1;
    }
    printf("[L5] flag=%d n=%d\n", flag, n);

    return negiw_11y_helper_entry(n);
}

/* ---- 第 4 跳: 循环累加噪音, 累加值不参与返回值 ---- */
static int negiw_11y_L4(int n) {
    int i;
    int sum = 0;

    for (i = 0; i < 4; i++) {
        sum += i;
    }
    printf("[L4] sum=%d n=%d\n", sum, n);

    return negiw_11y_L5(n);
}

/* ---- 第 3 跳: 数组填充并读出, 返回值仍直接用 n ---- */
static int negiw_11y_L3(int n) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i * 2;
    }
    printf("[L3] tmp[2]=%d n=%d\n", tmp[2], n);

    return negiw_11y_L4(n);
}

/* ---- 第 2 跳: 结构体读写, n 不经结构体往返 ---- */
static int negiw_11y_L2(int n) {
    struct negiw_11y_packet pk;

    pk.seq = n;
    pk.len = n * 2;
    printf("[L2] seq=%d len=%d\n", pk.seq, pk.len);

    return negiw_11y_L3(n);
}

/* ---- 第 1 跳: 指针别名只读解引用 + 独立条件分支 ---- */
static int negiw_11y_L1(int n) {
    const int *p = &n;
    int marker = 0;

    if (marker == 0) {
        marker = 1;
    }
    printf("[L1] marker=%d probe=%d\n", marker, *p);

    return negiw_11y_L2(n);
}

int func_negiw_11_y(void) {
    int arr[negiw_11y_CAP];
    int i;
    int idx;

    for (i = 0; i < negiw_11y_CAP; i++) {
        arr[i] = i + 1;
    }
    printf("[case_011] arr[0]=%d arr[9]=%d\n", arr[0], arr[negiw_11y_CAP - 1]);

    /* 合规: 链尾已把下标约束为非负且在 0..9 内 (返回 9) */
    idx = negiw_11y_L1(9);
    arr[idx] = 7;

    printf("[case_011] arr[5]=%d\n", arr[5]);
    return 0;	/* 合规 */
}
