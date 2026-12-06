/*************************************************************************************
文件名：oob_write_1.c
规则号：SAGA OOB_WRITE_S
规则描述：越界写入
级别：——
内容：OOB_WRITE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "OOB_WRITE_S-3-3.h"

/*************************************************************************************
函数名：func_oobw_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_1n_BUF_SIZE 10

typedef struct {
    int data[oobw_1n_BUF_SIZE];                 /* 有效索引 0..9 */
    int used;
} oobw_1n_Buffer;

/* 初始化缓冲区 */
static int oobw_1n_buf_init(oobw_1n_Buffer *buf) {
    int i;
    buf->used = 0;
    for (i = 0; i < oobw_1n_BUF_SIZE; i++) {
        buf->data[i] = i * 10;
        buf->used++;
    }
    return 0;
}

int func_oobw_1_n(void) {
    oobw_1n_Buffer buf;

    if (oobw_1n_buf_init(&buf) != 0) {
        return -1;
    }

    printf("[MAIN] used=%d\n", buf.used);

    /* 常量下标 10 越界写: 有效范围 0..9 */
    buf.data[10] = 0;  /* 不合规 */    /* OOB_WRITE_S: 常量下标 10 越界 */

    return 0;
}

/*************************************************************************************
函数名：func_oobw_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_1y_BUF_SIZE 10

typedef struct {
    int data[oobw_1y_BUF_SIZE];                 /* 有效索引 0..9 */
    int used;
} oobw_1y_Buffer;

/* 初始化缓冲区 */
static int oobw_1y_buf_init(oobw_1y_Buffer *buf) {
    int i;
    buf->used = 0;
    for (i = 0; i < oobw_1y_BUF_SIZE; i++) {
        buf->data[i] = i * 10;
        buf->used++;
    }
    return 0;
}

/* 修复: 安全写入, 下标越界时拒绝写入 */
static int oobw_1y_buf_set(oobw_1y_Buffer *buf, int idx, int value) {
    if (idx < 0 || idx >= oobw_1y_BUF_SIZE) {   /* 修复: 写入前校验下标 < 容量 */
        return -1;
    }
    buf->data[idx] = value;
    return 0;
}

int func_oobw_1_y(void) {
    oobw_1y_Buffer buf;

    if (oobw_1y_buf_init(&buf) != 0) {
        return -1;
    }

    printf("[MAIN] used=%d\n", buf.used);

    /* 修复: 写入结构体内合法槽位(末端), 不再越界 */
    if (oobw_1y_buf_set(&buf, oobw_1y_BUF_SIZE - 1, 0) != 0) {
        return -1;
    }

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_2n_CAPACITY 8

/* 按传入长度填充数组 */
static void oobw_2n_fill(int *arr, int len) {
    int i;
    for (i = 0; i < len; i++) {
        arr[i] = i + 1;  /* 不合规 */  /* OOB_WRITE_S: 变量 len 使下标越界写 */
    }
}

int func_oobw_2_n(void) {
    int values[oobw_2n_CAPACITY];
    int request = 12;                   /* 变量下标来源: 请求长度超出容量 */

    oobw_2n_fill(values, request);

    printf("[MAIN] values[0]=%d\n", values[0]);

    return 0;
}

/*************************************************************************************
函数名：func_oobw_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_2y_CAPACITY 8

/* 修复: 按容量钳制后的长度填充数组 */
static void oobw_2y_fill(int *arr, int cap, int len) {
    int i;
    int limit = len;

    if (limit > cap) {                  /* 修复: 变量长度不得超过容量 */
        limit = cap;
    }
    for (i = 0; i < limit; i++) {       /* 修复: 上界用 < */
        arr[i] = i + 1;
    }
}

int func_oobw_2_y(void) {
    int values[oobw_2y_CAPACITY];
    int request = 12;                   /* 请求长度超出容量, 由函数钳制 */

    oobw_2y_fill(values, oobw_2y_CAPACITY, request);

    printf("[MAIN] values[0]=%d\n", values[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_3n_COUNT 16

typedef struct {
    int  id;
    char tag;
} oobw_3n_Item;

int func_oobw_3_n(void) {
    oobw_3n_Item *items = (oobw_3n_Item *)malloc(oobw_3n_COUNT * sizeof(oobw_3n_Item));
    if (items == NULL) {
        return -1;
    }

    for (int i = 0; i <= oobw_3n_COUNT; i++) {  /* off-by-one: i 达 COUNT */
        items[i].id = i;  /* 不合规 */ /* OOB_WRITE_S: 堆数组下标 COUNT 越界 */
    }

    printf("[MAIN] items[0].id=%d\n", items[0].id);

    free(items);
    return 0;
}

/*************************************************************************************
函数名：func_oobw_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_3y_COUNT 16

typedef struct {
    int  id;
    char tag;
} oobw_3y_Item;

int func_oobw_3_y(void) {
    oobw_3y_Item *items = (oobw_3y_Item *)malloc(oobw_3y_COUNT * sizeof(oobw_3y_Item));
    if (items == NULL) {
        return -1;
    }

    for (int i = 0; i < oobw_3y_COUNT; i++) {   /* 修复: i 到 COUNT-1 为止 */
        items[i].id = i;
    }

    printf("[MAIN] items[0].id=%d\n", items[0].id);

    free(items);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_4n_SLOTS 6

int func_oobw_4_n(void) {
    int slots[oobw_4n_SLOTS];
    int index = oobw_4n_SLOTS - 2;              /* 初始 4, 合法 */
    int grow = 1;

    /* 3.14: 条件分支控制下标增长 */
    if (grow) {
        index += 4;                     /* index 变为 8, 超出容量 */
    }

    slots[index] = 123;  /* 不合规 */  /* OOB_WRITE_S: 分支后下标越界写 */

    printf("[MAIN] slots[0]=%d\n", slots[0]);

    return 0;
}

/*************************************************************************************
函数名：func_oobw_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_4y_SLOTS 6

int func_oobw_4_y(void) {
    int slots[oobw_4y_SLOTS];
    int index = oobw_4y_SLOTS - 2;              /* 初始 4, 合法 */
    int grow = 1;

    /* 条件分支仍控制下标增长 */
    if (grow) {
        index += 4;                     /* index 变为 8 */
    }

    /* 修复: 写入前校验上界, 越界则拒绝写入 */
    if (index < 0 || index >= oobw_4y_SLOTS) {
        printf("[MAIN] index %d out of range, skip write\n", index);
    } else {
        slots[index] = 123;
    }

    printf("[MAIN] slots[0]=%d\n", slots[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_5n_LEN 8

/* 向栈数组写 len 个元素 */
static void oobw_5n_write_all(int len) {
    int stack_buf[oobw_5n_LEN];
    int i;

    /* len 大于 LEN 时向栈缓冲区上界之外写入 */
    for (i = 0; i < len; i++) {
        stack_buf[i] = i;  /* 不合规 */  /* OOB_WRITE_S: 栈数组越界写 */
    }
}

int func_oobw_5_n(void) {
    oobw_5n_write_all(oobw_5n_LEN + 4);

    printf("[MAIN] done\n");
    return 0;
}

/*************************************************************************************
函数名：func_oobw_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_5y_LEN 8

/* 向栈数组写 len 个元素: 修复后长度不超过 LEN */
static void oobw_5y_write_all(int len) {
    int stack_buf[oobw_5y_LEN];
    int i;

    if (len > oobw_5y_LEN) {                    /* 修复: 长度不得超过栈缓冲区容量 */
        len = oobw_5y_LEN;
    }
    for (i = 0; i < len; i++) {         /* 修复: 上界用 < */
        stack_buf[i] = i;
    }

    printf("[MAIN] last=%d\n", stack_buf[len - 1]);
}

int func_oobw_5_y(void) {
    oobw_5y_write_all(oobw_5y_LEN + 4);                 /* 超长请求由函数内钳制 */

    printf("[MAIN] done\n");
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_6n_ROWS 4
#define oobw_6n_COLS 5

typedef struct {
    int grid[oobw_6n_ROWS][oobw_6n_COLS];               /* 有效行 0..3, 有效列 0..4 */
    int rows;
} oobw_6n_Matrix;

/* 按行填充矩阵: maxr 为最大行号, 循环取 <= 造成末行越界 */
static void oobw_6n_fill_grid(oobw_6n_Matrix *m, int maxr) {
    int r;
    int c;

    for (r = 0; r <= maxr; r++) {       /* r 可达 ROWS -> 行越界 */
        for (c = 0; c < oobw_6n_COLS; c++) {
            m->grid[r][c] = r * oobw_6n_COLS + c;  /* 不合规 */  /* OOB_WRITE_S: r==ROWS 行越界写 */
        }
    }
    m->rows = maxr + 1;
}

int func_oobw_6_n(void) {
    oobw_6n_Matrix m;

    oobw_6n_fill_grid(&m, oobw_6n_ROWS);                /* maxr = ROWS, 触发末行越界 */

    printf("[MAIN] rows=%d corner=%d\n", m.rows, m.grid[oobw_6n_ROWS - 1][oobw_6n_COLS - 1]);

    return 0;
}

/*************************************************************************************
函数名：func_oobw_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_6y_ROWS 4
#define oobw_6y_COLS 5

typedef struct {
    int grid[oobw_6y_ROWS][oobw_6y_COLS];               /* 有效行 0..3, 有效列 0..4 */
    int rows;
} oobw_6y_Matrix;

/* 按行填充矩阵: 修复后行数不超过 ROWS */
static void oobw_6y_fill_grid(oobw_6y_Matrix *m, int maxr) {
    int r;
    int c;

    if (maxr > oobw_6y_ROWS) {                  /* 修复: 行数不得超过 ROWS */
        maxr = oobw_6y_ROWS;
    }
    for (r = 0; r < maxr; r++) {        /* 修复: 上界用 < */
        for (c = 0; c < oobw_6y_COLS; c++) {
            m->grid[r][c] = r * oobw_6y_COLS + c;
        }
    }
    m->rows = maxr;
}

int func_oobw_6_y(void) {
    oobw_6y_Matrix m;

    oobw_6y_fill_grid(&m, oobw_6y_ROWS);                /* maxr = ROWS, 填满 0..ROWS-1 行 */

    printf("[MAIN] rows=%d corner=%d\n", m.rows, m.grid[oobw_6y_ROWS - 1][oobw_6y_COLS - 1]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_7n_CAP 8

typedef struct {
    int  len;
    char payload[oobw_7n_CAP];                  /* 有效索引 0..7 */
} oobw_7n_Msg;

/* 在指定槽位写入标记: 槽位越界时被分支修正为容量值(仍越界) */
static void oobw_7n_mark_slot(oobw_7n_Msg *m, int idx) {
    if (idx >= oobw_7n_CAP - 1) {
        idx = oobw_7n_CAP;                      /* 条件分支把下标顶到越界常量 */
    }
    m->payload[idx] = 'z';  /* 不合规 */  /* OOB_WRITE_S: 下标 CAP 越界写 */
    m->len = idx + 1;
}

int func_oobw_7_n(void) {
    oobw_7n_Msg *m = (oobw_7n_Msg *)malloc(sizeof(oobw_7n_Msg));
    if (m == NULL) {
        return -1;
    }

    m->len = 0;
    oobw_7n_mark_slot(m, oobw_7n_CAP - 1);              /* 传入 CAP-1 触发分支 */

    printf("[MAIN] len=%d first=%c\n", m->len, m->payload[0]);

    free(m);
    return 0;
}

/*************************************************************************************
函数名：func_oobw_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_7y_CAP 8

typedef struct {
    int  len;
    char payload[oobw_7y_CAP];                  /* 有效索引 0..7 */
} oobw_7y_Msg;

/* 在指定槽位写入标记: 下标越界时钳制到合法范围 */
static void oobw_7y_mark_slot(oobw_7y_Msg *m, int idx) {
    if (idx >= oobw_7y_CAP) {
        idx = oobw_7y_CAP - 1;                  /* 修复: 钳制到最大合法下标 */
    }
    if (idx < 0) {
        idx = 0;                        /* 修复: 钳制到最小合法下标 */
    }
    m->payload[idx] = 'z';              /* 修复: idx 合法, 不再越界 */
    m->len = idx + 1;
}

int func_oobw_7_y(void) {
    oobw_7y_Msg *m = (oobw_7y_Msg *)malloc(sizeof(oobw_7y_Msg));
    if (m == NULL) {
        return -1;
    }

    m->len = 0;
    oobw_7y_mark_slot(m, oobw_7y_CAP - 1);              /* 传入 CAP-1 触发分支 */

    printf("[MAIN] len=%d first=%c\n", m->len, m->payload[0]);

    free(m);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_8n_N 6

/* 最内层: 按 n 个元素写入, 循环取 <= 造成末尾越界写 */
static void oobw_8n_fill_inner(int *dst, int n) {
    int i;

    for (i = 0; i <= n; i++) {          /* i 可达 n -> 越界写一格 */
        dst[i] = i * 3;  /* 不合规 */  /* OOB_WRITE_S: i==n 越界写 */
    }
}

/* 中间层: 建立别名指针后继续向下传递 */
static void oobw_8n_fill_outer(int *dst, int n) {
    int *alias = dst;                   /* 别名指针 */

    oobw_8n_fill_inner(alias, n);
}

int func_oobw_8_n(void) {
    int *heap = (int *)malloc(oobw_8n_N * sizeof(int));
    int  i;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < oobw_8n_N; i++) {
        heap[i] = 0;
    }

    oobw_8n_fill_outer(heap, oobw_8n_N);

    printf("[MAIN] heap0=%d\n", heap[0]);

    free(heap);
    return 0;
}

/*************************************************************************************
函数名：func_oobw_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_8y_N 6

/* 最内层: 按 n 个元素写入 */
static void oobw_8y_fill_inner(int *dst, int n) {
    int i;

    for (i = 0; i < n; i++) {           /* 修复: 上界用 < */
        dst[i] = i * 3;
    }
}

/* 中间层: 建立别名指针后继续向下传递 */
static void oobw_8y_fill_outer(int *dst, int n) {
    int *alias = dst;                   /* 别名指针 */

    oobw_8y_fill_inner(alias, n);
}

int func_oobw_8_y(void) {
    int *heap = (int *)malloc(oobw_8y_N * sizeof(int));
    int  i;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < oobw_8y_N; i++) {
        heap[i] = 0;
    }

    oobw_8y_fill_outer(heap, oobw_8y_N);

    printf("[MAIN] heap0=%d\n", heap[0]);

    free(heap);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_9n_ROWS 4
#define oobw_9n_COLS 5

/* 填充 rows 行二维数组: 行循环取 <= rows 造成末行越界 */
static void oobw_9n_fill_rows(int (*grid)[oobw_9n_COLS], int rows) {
    int r;
    int c;

    for (r = 0; r <= rows; r++) {       /* r 可达 rows -> 行越界 */
        for (c = 0; c < oobw_9n_COLS; c++) {
            grid[r][c] = r * oobw_9n_COLS + c;  /* 不合规 */  /* OOB_WRITE_S: r==ROWS 行越界写 */
        }
    }
}

int func_oobw_9_n(void) {
    int grid[oobw_9n_ROWS][oobw_9n_COLS];               /* 栈上二维数组 */
    int limit = oobw_9n_ROWS;

    /* 条件分支决定传入的行数上界 */
    if (limit > 0) {
        oobw_9n_fill_rows(grid, limit);
    }

    printf("[MAIN] grid00=%d grid33=%d\n", grid[0][0], grid[oobw_9n_ROWS - 1][oobw_9n_COLS - 1]);

    return 0;
}

/*************************************************************************************
函数名：func_oobw_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_9y_ROWS 4
#define oobw_9y_COLS 5

/* 填充 rows 行二维数组 */
static void oobw_9y_fill_rows(int (*grid)[oobw_9y_COLS], int rows) {
    int r;
    int c;

    for (r = 0; r < rows; r++) {        /* 修复: 上界用 < */
        for (c = 0; c < oobw_9y_COLS; c++) {
            grid[r][c] = r * oobw_9y_COLS + c;
        }
    }
}

int func_oobw_9_y(void) {
    int grid[oobw_9y_ROWS][oobw_9y_COLS];               /* 栈上二维数组 */
    int limit = oobw_9y_ROWS;

    /* 条件分支决定传入的行数上界 */
    if (limit > 0) {
        oobw_9y_fill_rows(grid, limit);         /* rows == ROWS, 恰好填满 0..ROWS-1 */
    }

    printf("[MAIN] grid00=%d grid33=%d\n", grid[0][0], grid[oobw_9y_ROWS - 1][oobw_9y_COLS - 1]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobw_10n_DIM 4

typedef struct {
    int id;
    int weight;
} oobw_10n_Item;

typedef struct {
    int tag;                            /* 元素个数 */
    int flags;                          /* 装配开关 */
} oobw_10n_Cfg;

/* 按 n 个元素写堆结构体数组: 循环取 <= 造成末尾越界写 */
static void oobw_10n_fill_items(oobw_10n_Item *items, int n) {
    int i;

    for (i = 0; i <= n; i++) {          /* i 可达 n -> 越界写一格 */
        items[i].id = i;  /* 不合规 */ /* OOB_WRITE_S: i==n 越界写堆结构体数组 */
        items[i].weight = i * 2;  /* 不合规 */  /* OOB_WRITE_S: 同一越界元素的成员写 */
    }
}

/* 装配函数: 用配置结构体成员转发元素个数, 条件分支控制是否填充 */
static int oobw_10n_assemble(oobw_10n_Item *items, int n) {
    oobw_10n_Cfg cfg;

    cfg.tag = n;
    cfg.flags = 1;
    if (cfg.flags) {
        oobw_10n_fill_items(items, cfg.tag);     /* tag == DIM, 触发越界 */
    }
    return cfg.tag;
}

int func_oobw_10_n(void) {
    oobw_10n_Item *items = (oobw_10n_Item *)malloc(oobw_10n_DIM * sizeof(oobw_10n_Item));
    int   i;

    if (items == NULL) {
        return -1;
    }

    memset(items, 0, oobw_10n_DIM * sizeof(oobw_10n_Item));
    for (i = 0; i < oobw_10n_DIM; i++) {
        items[i].id = i + 1;
    }

    oobw_10n_assemble(items, oobw_10n_DIM);

    printf("[MAIN] items0 id=%d weight=%d\n", items[0].id, items[0].weight);

    free(items);
    return 0;
}

/*************************************************************************************
函数名：func_oobw_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobw_10y_DIM 4

typedef struct {
    int id;
    int weight;
} oobw_10y_Item;

typedef struct {
    int tag;                            /* 元素个数 */
    int flags;                          /* 装配开关 */
} oobw_10y_Cfg;

/* 按 n 个元素写堆结构体数组 */
static void oobw_10y_fill_items(oobw_10y_Item *items, int n) {
    int i;

    for (i = 0; i < n; i++) {           /* 修复: 上界用 < */
        items[i].id = i;
        items[i].weight = i * 2;
    }
}

/* 装配函数: 用配置结构体成员转发元素个数, 条件分支控制是否填充 */
static int oobw_10y_assemble(oobw_10y_Item *items, int n) {
    oobw_10y_Cfg cfg;

    cfg.tag = n;
    cfg.flags = 1;
    if (cfg.flags) {
        oobw_10y_fill_items(items, cfg.tag);     /* tag == DIM, 写满 0..DIM-1 */
    }
    return cfg.tag;
}

int func_oobw_10_y(void) {
    oobw_10y_Item *items = (oobw_10y_Item *)malloc(oobw_10y_DIM * sizeof(oobw_10y_Item));
    int   i;

    if (items == NULL) {
        return -1;
    }

    memset(items, 0, oobw_10y_DIM * sizeof(oobw_10y_Item));
    for (i = 0; i < oobw_10y_DIM; i++) {
        items[i].id = i + 1;
    }

    oobw_10y_assemble(items, oobw_10y_DIM);

    printf("[MAIN] items0 id=%d weight=%d\n", items[0].id, items[0].weight);

    free(items);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_11_n
合规性：不合规
用例描述：OOB_WRITE_S case_011 bad
**************************************************************************************/
/* ---- 结构体封装 + 多层调用链 + 越界写入: 必定触发 OOB_WRITE_S ---- */

#define oobw_11n_BUF_SIZE 10

typedef struct {
    int data[oobw_11n_BUF_SIZE];  /* 缓冲区定义点: int[10], 有效索引 0..9 */
    int used;
    int mode;
} oobw_11n_Buffer;

/* 辅助函数: 初始化缓冲区 */
static int oobw_11n_buf_init(oobw_11n_Buffer *buf) {
    buf->used = 0;
    buf->mode = 0;
    for (int i = 0; i < oobw_11n_BUF_SIZE; i++) {
        buf->data[i] = i * 10;
        buf->used++;
    }
    return 0;
}

/* 辅助函数: 变换数据处理 */
static int oobw_11n_process_value(int val) {
    return val * 2 + 1;
}

int func_oobw_11_n(void) {
    oobw_11n_Buffer buf;
    int init_ok;

    /* 1. 初始化: 通过辅助函数填充 */
    init_ok = oobw_11n_buf_init(&buf);

    printf("[MAIN] init=%d, used=%d\n", init_ok, buf.used);

    /*
     * 2. 越界写入点(SINK): 直接使用常量索引 10 写入结构体成员数组
     * buf.data 有效索引为 0..9, data[10] 超出缓冲区边界
     * 必定触发, 不依赖外部输入
     */
    buf.data[10] = 0;  /* OOB_WRITE_S: 索引10超出 int[10] 范围 */  /* 不合规 */

    int result = oobw_11n_process_value(buf.data[0]);
    printf("[MAIN] buf.data[0]=%d, result=%d\n", buf.data[0], result);
    return 0;
}

/*************************************************************************************
函数名：func_oobw_11_y
合规性：合规
用例描述：OOB_WRITE_S case_011 good
**************************************************************************************/
/* ---- 结构体封装 + 多层调用链 + 合规写入: 不触发 OOB_WRITE_S ---- */

#define oobw_11y_BUF_SIZE 10

typedef struct {
    int data[oobw_11y_BUF_SIZE];  /* 缓冲区定义点: int[10], 有效索引 0..9 */
    int used;
    int mode;
} oobw_11y_Buffer;

/* 辅助函数: 初始化缓冲区 */
static int oobw_11y_buf_init(oobw_11y_Buffer *buf) {
    buf->used = 0;
    buf->mode = 0;
    for (int i = 0; i < oobw_11y_BUF_SIZE; i++) {
        buf->data[i] = i * 10;
        buf->used++;
    }
    return 0;
}

/* 辅助函数: 变换数据处理 */
static int oobw_11y_process_value(int val) {
    return val * 2 + 1;
}

/* 修复: 安全写入, 越界下标被拒绝 */
static int oobw_11y_buf_set(oobw_11y_Buffer *buf, int idx, int value) {
    if (idx < 0 || idx >= oobw_11y_BUF_SIZE) {
        return -1;
    }
    buf->data[idx] = value;
    return 0;
}

int func_oobw_11_y(void) {
    oobw_11y_Buffer buf;
    int init_ok;

    /* 1. 初始化: 通过辅助函数填充 */
    init_ok = oobw_11y_buf_init(&buf);

    printf("[MAIN] init=%d, used=%d\n", init_ok, buf.used);

    /* 2. 合规写入: 下标限制在有效范围内(末端元素) */
    if (oobw_11y_buf_set(&buf, oobw_11y_BUF_SIZE - 1, 0) != 0) {
        return -1;
    }

    int result = oobw_11y_process_value(buf.data[0]);
    printf("[MAIN] buf.data[0]=%d, result=%d\n", buf.data[0], result);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_12_n
合规性：不合规
用例描述：OOB_WRITE_S case_012 bad
**************************************************************************************/
/* ---- 结构体数组越界写入: 必定触发 OOB_WRITE_S ---- */

#define oobw_12n_MAX_ENTRIES 8

/* 记录结构体 */
typedef struct {
    int id;
    int value;
} oobw_12n_Record;

/* 表结构体: 包含固定大小的记录数组 */
typedef struct {
    oobw_12n_Record entries[oobw_12n_MAX_ENTRIES];  /* 缓冲区定义点: Record[8], 索引 0..7 */
} oobw_12n_Table;

int func_oobw_12_n(void) {
    oobw_12n_Table table;

    /* 初始化 */
    for (int i = 0; i < oobw_12n_MAX_ENTRIES; i++) {
        table.entries[i].id = i;
        table.entries[i].value = i * 100;
    }

    printf("[MAIN] %d entries\n", oobw_12n_MAX_ENTRIES);

    /*
     * off-by-one 循环: i <= MAX_ENTRIES 导致 i 遍历 0..8
     * i==8 时 table.entries[8].value 越界写入
     */
    for (int i = 0; i <= oobw_12n_MAX_ENTRIES; i++) {  /* BUG: off-by-one */
        /* 越界写入点(SINK): i==8 时 entries[8] 超出缓冲区 */
        table.entries[i].value = i * 200;  /* OOB_WRITE_S: i==8 越界 */  /* 不合规 */
    }

    printf("[MAIN] Done\n");
    return 0;
}

/*************************************************************************************
函数名：func_oobw_12_y
合规性：合规
用例描述：OOB_WRITE_S case_012 good
**************************************************************************************/
/* ---- 结构体数组合规写入: 不触发 OOB_WRITE_S ---- */

#define oobw_12y_MAX_ENTRIES 8

/* 记录结构体 */
typedef struct {
    int id;
    int value;
} oobw_12y_Record;

/* 表结构体: 包含固定大小的记录数组 */
typedef struct {
    oobw_12y_Record entries[oobw_12y_MAX_ENTRIES];  /* 缓冲区定义点: Record[8], 索引 0..7 */
} oobw_12y_Table;

int func_oobw_12_y(void) {
    oobw_12y_Table table;

    /* 初始化 */
    for (int i = 0; i < oobw_12y_MAX_ENTRIES; i++) {
        table.entries[i].id = i;
        table.entries[i].value = i * 100;
    }

    printf("[MAIN] %d entries\n", oobw_12y_MAX_ENTRIES);

    /* 修复: off-by-one 已消除, i 只遍历 0..MAX_ENTRIES-1 */
    for (int i = 0; i < oobw_12y_MAX_ENTRIES; i++) {
        table.entries[i].value = i * 200;
    }

    printf("[MAIN] Done\n");
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_13_n
合规性：不合规
用例描述：OOB_WRITE_S case_013 bad
**************************************************************************************/
/* ---- for循环 + argv条件越界写入 ---- */

#define oobw_13n_BUF_SIZE 10

int func_oobw_13_n(void) {
    static volatile int oobw_13n_argc_seed;
    int argc = oobw_13n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    /* 缓冲区定义点: int[10], 有效索引 0..9 */
    int arr[oobw_13n_BUF_SIZE];

    /* 初始化 */
    for (int i = 0; i < oobw_13n_BUF_SIZE; i++) {
        arr[i] = 0;
    }

    /*
     * 条件触发: argv[1] 决定循环是否越界
     * - 无参数或 argv[1] != "1": loop_max = BUF_SIZE-1, 安全
     * - argv[1] == "1": loop_max = BUF_SIZE, 触发越界写入
     */
    int loop_max = oobw_13n_BUF_SIZE - 1;  /* 默认安全 */
    if (argc > 1 && argv[1][0] == '1') {
        loop_max = oobw_13n_BUF_SIZE;  /* 越界 */
    }

    printf("[MAIN] loop_max=%d (BUF_SIZE=%d)\n", loop_max, oobw_13n_BUF_SIZE);

    /*
     * 越界写入点(SINK): loop_max==10 时 i 到达 10, arr[10] 越界写入
     */
    for (int i = 0; i <= loop_max; i++) {
        arr[i] = 0xFF;  /* OOB_WRITE_S: i==10 时越界 */  /* 不合规 */
    }

    printf("[MAIN] Done\n");
    return 0;
}

/*************************************************************************************
函数名：func_oobw_13_y
合规性：合规
用例描述：OOB_WRITE_S case_013 good
**************************************************************************************/
/* ---- for循环 + argv条件合规写入 ---- */

#define oobw_13y_BUF_SIZE 10

int func_oobw_13_y(void) {
    static volatile int oobw_13y_argc_seed;
    int argc = oobw_13y_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    /* 缓冲区定义点: int[10], 有效索引 0..9 */
    int arr[oobw_13y_BUF_SIZE];

    /* 初始化 */
    for (int i = 0; i < oobw_13y_BUF_SIZE; i++) {
        arr[i] = 0;
    }

    /*
     * 条件分支仍由 argv[1] 控制取用的循环上界
     * - 默认 loop_max = BUF_SIZE-1
     * - argv[1] == "1" 时请求填满全缓冲区, 仍为合法上界 BUF_SIZE-1
     */
    int loop_max = oobw_13y_BUF_SIZE - 1;  /* 默认安全 */
    if (argc > 1 && argv[1][0] == '1') {
        loop_max = oobw_13y_BUF_SIZE - 1;  /* 修复: 最大下标为 BUF_SIZE-1, 合法 */
    }

    printf("[MAIN] loop_max=%d (BUF_SIZE=%d)\n", loop_max, oobw_13y_BUF_SIZE);

    /* 修复: 下标不超过 loop_max, 且 loop_max <= BUF_SIZE-1 */
    for (int i = 0; i <= loop_max; i++) {
        arr[i] = 0xFF;
    }

    printf("[MAIN] Done\n");
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_14_n
合规性：不合规
用例描述：case_014: 跨文件越界写 —— helper 提供越界索引, main 据此写数组
**************************************************************************************/
#define oobw_14n_CAP 10

/* main 内 wrapper: 对跨文件返回值再做一次变换, 增加调用层 */
static int oobw_14n_resolve_slot(void) {
    int slot = oobw_14n_next_slot();
    return slot;  /* 10, 超出 0..9 有效范围 */
}

int func_oobw_14_n(void) {
    int array[oobw_14n_CAP];
    int i;

    /* 先正常填充, 保证缓冲区被读用, 避免无用变量告警 */
    for (i = 0; i < oobw_14n_CAP; i++) {
        array[i] = i * 3;
    }
    printf("[case_014] array[0]=%d array[9]=%d\n", array[0], array[oobw_14n_CAP - 1]);

    /* ==== SINK: 跨文件取回的越界索引直接作下标写入 ==== */
    array[oobw_14n_resolve_slot()] = 0;  /* 不合规 */  /* OOB_WRITE_S: 索引10超出 int[10] */
    /* ==== END SINK ==== */

    printf("[case_014] array[0]=%d\n", array[0]);
    return 0;
}

/*************************************************************************************
函数名：func_oobw_14_y
合规性：合规
用例描述：case_014 合规样例: 跨文件取回的索引始终在有效范围内
**************************************************************************************/
#define oobw_14y_CAP 10

/* main 内 wrapper: 对跨文件返回值再做一次变换, 增加调用层 */
static int oobw_14y_resolve_slot(void) {
    int slot = oobw_14y_next_slot();
    return slot;  /* 0, 在 0..9 有效范围内 */
}

int func_oobw_14_y(void) {
    int array[oobw_14y_CAP];
    int i;

    for (i = 0; i < oobw_14y_CAP; i++) {
        array[i] = i * 3;
    }
    printf("[case_014] array[0]=%d array[9]=%d\n", array[0], array[oobw_14y_CAP - 1]);

    /* 合规: 索引来自受约束的 next_slot(), 不会越界 */
    array[oobw_14y_resolve_slot()] = 0;

    printf("[case_014] array[0]=%d\n", array[0]);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobw_15_n
合规性：不合规
用例描述：case_015: 缓冲区溢出(写) —— 跨文件 10 跳调用链产生的越界下标
**************************************************************************************/
#define oobw_15n_CAP 10

/* 中间层使用的结构体: 仅用于制造真实数据操作 */
struct oobw_15n_packet {
    int seq;
    int len;
};

/* ---- 第 5 跳: 条件分支, 随后跨文件调用 helper_entry ---- */
static int oobw_15n_L5(int n) {
    int flag = 0;

    if (n > 0) {
        flag = 1;
    }
    printf("[L5] flag=%d n=%d\n", flag, n);

    return oobw_15n_helper_entry(n);
}

/* ---- 第 4 跳: 循环累加噪音, 累加值不参与返回值 ---- */
static int oobw_15n_L4(int n) {
    int i;
    int sum = 0;

    for (i = 0; i < 4; i++) {
        sum += i;
    }
    printf("[L4] sum=%d n=%d\n", sum, n);

    return oobw_15n_L5(n);
}

/* ---- 第 3 跳: 数组填充并读出, 返回值仍直接用 n ---- */
static int oobw_15n_L3(int n) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i * 2;
    }
    printf("[L3] tmp[2]=%d n=%d\n", tmp[2], n);

    return oobw_15n_L4(n);
}

/* ---- 第 2 跳: 结构体读写, n 不经结构体往返 ---- */
static int oobw_15n_L2(int n) {
    struct oobw_15n_packet pk;

    pk.seq = n;
    pk.len = n * 2;
    printf("[L2] seq=%d len=%d\n", pk.seq, pk.len);

    return oobw_15n_L3(n);
}

/* ---- 第 1 跳: 指针别名只读解引用 + 独立条件分支 ---- */
static int oobw_15n_L1(int n) {
    const int *p = &n;
    int marker = 0;

    if (marker == 0) {
        marker = 1;
    }
    printf("[L1] marker=%d probe=%d\n", marker, *p);

    return oobw_15n_L2(n);
}

int func_oobw_15_n(void) {
    int arr[oobw_15n_CAP];
    int i;
    int idx;

    /* 正常填充并读用一次, 避免无用变量告警 */
    for (i = 0; i < oobw_15n_CAP; i++) {
        arr[i] = i * 3;
    }
    printf("[case_015] arr[0]=%d arr[9]=%d\n", arr[0], arr[oobw_15n_CAP - 1]);

    /* ==== SINK: 跨文件 10 跳链回传的越界下标直接作下标写入 ==== */
    idx = oobw_15n_L1(9);            /* 10 跳后返回 10, 超出 0..9 */
    arr[idx] = 5;  /* 不合规 */  /* OOB_WRITE_S: 索引 10 越界写 int[10] */
    /* ==== END SINK ==== */

    printf("[case_015] arr[6]=%d\n", arr[6]);
    return 0;
}

/*************************************************************************************
函数名：func_oobw_15_y
合规性：合规
用例描述：case_015 合规样例: 同样跨文件 10 跳调用链, 链尾把下标约束在有效范围内
**************************************************************************************/
#define oobw_15y_CAP 10

/* 中间层使用的结构体: 仅用于制造真实数据操作 */
struct oobw_15y_packet {
    int seq;
    int len;
};

/* ---- 第 5 跳: 条件分支, 随后跨文件调用 helper_entry ---- */
static int oobw_15y_L5(int n) {
    int flag = 0;

    if (n > 0) {
        flag = 1;
    }
    printf("[L5] flag=%d n=%d\n", flag, n);

    return oobw_15y_helper_entry(n);
}

/* ---- 第 4 跳: 循环累加噪音, 累加值不参与返回值 ---- */
static int oobw_15y_L4(int n) {
    int i;
    int sum = 0;

    for (i = 0; i < 4; i++) {
        sum += i;
    }
    printf("[L4] sum=%d n=%d\n", sum, n);

    return oobw_15y_L5(n);
}

/* ---- 第 3 跳: 数组填充并读出, 返回值仍直接用 n ---- */
static int oobw_15y_L3(int n) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i * 2;
    }
    printf("[L3] tmp[2]=%d n=%d\n", tmp[2], n);

    return oobw_15y_L4(n);
}

/* ---- 第 2 跳: 结构体读写, n 不经结构体往返 ---- */
static int oobw_15y_L2(int n) {
    struct oobw_15y_packet pk;

    pk.seq = n;
    pk.len = n * 2;
    printf("[L2] seq=%d len=%d\n", pk.seq, pk.len);

    return oobw_15y_L3(n);
}

/* ---- 第 1 跳: 指针别名只读解引用 + 独立条件分支 ---- */
static int oobw_15y_L1(int n) {
    const int *p = &n;
    int marker = 0;

    if (marker == 0) {
        marker = 1;
    }
    printf("[L1] marker=%d probe=%d\n", marker, *p);

    return oobw_15y_L2(n);
}

int func_oobw_15_y(void) {
    int arr[oobw_15y_CAP];
    int i;
    int idx;

    for (i = 0; i < oobw_15y_CAP; i++) {
        arr[i] = i * 3;
    }
    printf("[case_015] arr[0]=%d arr[9]=%d\n", arr[0], arr[oobw_15y_CAP - 1]);

    /* 合规: 链尾已把下标约束在 0..9 (返回 9), 不会越界 */
    idx = oobw_15y_L1(9);
    arr[idx] = 5;

    printf("[case_015] arr[6]=%d\n", arr[6]);
    return 0;	/* 合规 */
}
