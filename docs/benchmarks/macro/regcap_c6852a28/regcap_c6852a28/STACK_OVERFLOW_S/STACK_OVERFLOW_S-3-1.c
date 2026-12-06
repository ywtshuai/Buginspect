/*************************************************************************************
文件名：stack_overflow_1.c
规则号：SAGA STACK_OVERFLOW_S
规则描述：栈写入向上溢出
级别：——
内容：STACK_OVERFLOW_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include "STACK_OVERFLOW_S-3-3.h"

/*************************************************************************************
函数名：func_stkovf_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_1n_SLOT 16

/* 将工作区元素填满, 循环边界多写一格 */
static void stkovf_1n_fill_workspace(void) {
    char workspace[stkovf_1n_SLOT];
    int i;

    for (i = 0; i <= stkovf_1n_SLOT; i++) {   /* off-by-one: i 可达 SLOT */
        workspace[i] = (char)i;  /* 不合规 */
    }
    printf("[FILL] first=%d\n", workspace[0]);
}

int func_stkovf_1_n(void) {
    stkovf_1n_fill_workspace();
    printf("[MAIN] done\n");
    return 0;
}

/*************************************************************************************
函数名：func_stkovf_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_1y_SLOT 16

/* 将工作区元素填满, 循环边界修正为不含容量本身 */
static void stkovf_1y_fill_workspace(void) {
    char workspace[stkovf_1y_SLOT];
    int i;

    for (i = 0; i < stkovf_1y_SLOT; i++) {    /* 修复: i 最大为 SLOT-1 */
        workspace[i] = (char)i;
    }
    printf("[FILL] first=%d\n", workspace[0]);
}

int func_stkovf_1_y(void) {
    stkovf_1y_fill_workspace();
    printf("[MAIN] done\n");
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_2n_SIZE 32

static int stkovf_2n_get_index(void)
{
    static volatile int stkovf_2n_stkovf_2n_get_index_seed;
    return (int)stkovf_2n_stkovf_2n_get_index_seed;
}

/* 依据外部索引写入栈缓冲区 */
static int stkovf_2n_store_by_index(void) {
    char buf[stkovf_2n_SIZE];
    int idx = stkovf_2n_get_index();

    buf[0] = 0;             /* 先做一次合法写入以使用缓冲区 */
    /* 条件 i <= SIZE 意味着 true 分支中 idx 可能取到 SIZE */
    if (0 < idx && idx <= stkovf_2n_SIZE) {
        buf[idx] = 1;  /* 不合规 */
    }
    printf("[STORE] head=%d\n", buf[0]);
    return 0;
}

int func_stkovf_2_n(void) {
    return stkovf_2n_store_by_index();
}

/*************************************************************************************
函数名：func_stkovf_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_2y_SIZE 32

static int stkovf_2y_get_index(void)
{
    static volatile int stkovf_2y_stkovf_2y_get_index_seed;
    return (int)stkovf_2y_stkovf_2y_get_index_seed;
}

/* 依据外部索引写入栈缓冲区 */
static int stkovf_2y_store_by_index(void) {
    char buf[stkovf_2y_SIZE];
    int idx = stkovf_2y_get_index();

    buf[0] = 0;             /* 先做一次合法写入以使用缓冲区 */
    /* 修复: idx < SIZE 时下标才在合法范围内 */
    if (0 < idx && idx < stkovf_2y_SIZE) {
        buf[idx] = 1;
    }
    printf("[STORE] head=%d\n", buf[0]);
    return 0;
}

int func_stkovf_2_y(void) {
    return stkovf_2y_store_by_index();	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_3n_CAP 24

typedef struct {
    char payload[stkovf_3n_CAP];      /* 有效索引 0..CAP-1 */
    int  checksum;
} stkovf_3n_Frame;

/* 构造一帧并写入哨兵（结构体为函数内栈变量） */
static int stkovf_3n_make_frame(void) {
    stkovf_3n_Frame f;
    int i;
    for (i = 0; i < stkovf_3n_CAP; i++) {
        f.payload[i] = (char)(i & 0x7f);
    }
    f.checksum = 0;
    /* 常量下标 CAP 落在数组之外 */
    f.payload[stkovf_3n_CAP] = '\0';  /* 不合规 */
    return f.checksum;
}

int func_stkovf_3_n(void) {
    printf("[MAIN] checksum=%d\n", stkovf_3n_make_frame());
    return 0;
}

/*************************************************************************************
函数名：func_stkovf_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_3y_CAP 24

typedef struct {
    char payload[stkovf_3y_CAP];      /* 有效索引 0..CAP-1 */
    int  checksum;
} stkovf_3y_Frame;

/* 构造一帧并写入哨兵（结构体为函数内栈变量） */
static int stkovf_3y_make_frame(void) {
    stkovf_3y_Frame f;
    int i;
    for (i = 0; i < stkovf_3y_CAP; i++) {
        f.payload[i] = (char)(i & 0x7f);
    }
    f.checksum = 0;
    /* 修复: 常量下标 CAP-1 为最后一个合法元素 */
    f.payload[stkovf_3y_CAP - 1] = '\0';
    return f.checksum;
}

int func_stkovf_3_y(void) {
    printf("[MAIN] checksum=%d\n", stkovf_3y_make_frame());
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_4n_LEN 8

/* 将被调函数内的栈数组写满 len 个元素 */
static void stkovf_4n_write_block(int len) {
    int local[stkovf_4n_LEN];
    int i;

    /* len 大于 LEN 时向栈缓冲区上界之外写入 */
    for (i = 0; i < len; i++) {
        local[i] = i;  /* 不合规 */
    }
    printf("[WRITE] head=%d\n", local[0]);
}

int func_stkovf_4_n(void) {
    /* 传入长度超出目标栈缓冲区容量 4 个元素 */
    stkovf_4n_write_block(stkovf_4n_LEN + 4);
    printf("[MAIN] done\n");
    return 0;
}

/*************************************************************************************
函数名：func_stkovf_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_4y_LEN 8

/* 将被调函数内的栈数组写满 len 个元素 */
static void stkovf_4y_write_block(int len) {
    int local[stkovf_4y_LEN];
    int i;

    /* 修复: 入参上界收敛, 保证不越界 */
    if (len > stkovf_4y_LEN) {
        len = stkovf_4y_LEN;
    }
    if (len < 0) {
        len = 0;
    }

    for (i = 0; i < len; i++) {
        local[i] = i;
    }
    printf("[WRITE] head=%d\n", local[0]);
}

int func_stkovf_4_y(void) {
    /* 传入长度超出目标栈缓冲区容量 4 个元素 */
    stkovf_4y_write_block(stkovf_4y_LEN + 4);
    printf("[MAIN] done\n");
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_5n_ROWS 4
#define stkovf_5n_COLS 6

/* 按行写入二维矩阵, 行下标可达 ROWS */
static void stkovf_5n_fill_matrix(void) {
    int matrix[stkovf_5n_ROWS][stkovf_5n_COLS];
    int r, c;

    for (r = 0; r <= stkovf_5n_ROWS; r++) {       /* off-by-one: r 可达 ROWS */
        for (c = 0; c < stkovf_5n_COLS; c++) {
            matrix[r][c] = r * stkovf_5n_COLS + c;  /* 不合规 */
        }
    }
    printf("[MAIN] ok=%d\n", matrix[0][0]);
}

int func_stkovf_5_n(void) {
    stkovf_5n_fill_matrix();
    return 0;
}

/*************************************************************************************
函数名：func_stkovf_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_5y_ROWS 4
#define stkovf_5y_COLS 6

/* 按行写入二维矩阵, 行下标严格小于 ROWS */
static void stkovf_5y_fill_matrix(void) {
    int matrix[stkovf_5y_ROWS][stkovf_5y_COLS];
    int r, c;

    for (r = 0; r < stkovf_5y_ROWS; r++) {        /* 修复: r 最大为 ROWS-1 */
        for (c = 0; c < stkovf_5y_COLS; c++) {
            matrix[r][c] = r * stkovf_5y_COLS + c;
        }
    }
    printf("[MAIN] ok=%d\n", matrix[0][0]);
}

int func_stkovf_5_y(void) {
    stkovf_5y_fill_matrix();
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_6n_LIMIT 12

/* 通过别名指针链写入栈工作区, 循环边界多写一格 */
static int stkovf_6n_stage_alias(void) {
    int area[stkovf_6n_LIMIT];
    int *alias;
    int *cursor;
    int i;

    alias = area;
    cursor = alias;         /* 二级别名链: cursor -> alias -> area */

    for (i = 0; i <= stkovf_6n_LIMIT; i++) {   /* off-by-one: i 可达 LIMIT */
        cursor[i] = i;  /* 不合规 */
    }

    printf("[STAGE] head=%d\n", area[0]);
    return 0;
}

int func_stkovf_6_n(void) {
    return stkovf_6n_stage_alias();
}

/*************************************************************************************
函数名：func_stkovf_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_6y_LIMIT 12

/* 通过别名指针链写入栈工作区, 循环边界修正 */
static int stkovf_6y_stage_alias(void) {
    int area[stkovf_6y_LIMIT];
    int *alias;
    int *cursor;
    int i;

    alias = area;
    cursor = alias;         /* 二级别名链: cursor -> alias -> area */

    for (i = 0; i < stkovf_6y_LIMIT; i++) {    /* 修复: i 最大为 LIMIT-1 */
        cursor[i] = i;
    }

    printf("[STAGE] head=%d\n", area[0]);
    return 0;
}

int func_stkovf_6_y(void) {
    return stkovf_6y_stage_alias();	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_7n_CAP 18

typedef struct {
    char data[stkovf_7n_CAP];         /* 有效索引 0..CAP-1 */
    int  len;
} stkovf_7n_Chunk;

/* 填充结构体数据区, 再以别名指针写出边界（结构体为函数内栈变量） */
static int stkovf_7n_fill_chunk(int k) {
    stkovf_7n_Chunk c;
    char *base = c.data;    /* 别名: 指向成员数组首地址 */
    int i;

    for (i = 0; i < stkovf_7n_CAP; i++) {
        base[i] = (char)(i & 0x7f);
    }

    /* 边界判断 k <= CAP 允许 k 取到 CAP, 通过别名越界写 */
    if (0 < k && k <= stkovf_7n_CAP) {
        base[k] = 'Z';  /* 不合规 */
    }

    c.len = stkovf_7n_CAP;
    printf("[FILL] d0=%d\n", c.data[0]);
    return c.len;
}

int func_stkovf_7_n(void) {
    int n = stkovf_7n_fill_chunk(stkovf_7n_CAP);   /* k 恰好等于容量 */
    printf("[MAIN] len=%d\n", n);
    return 0;
}

/*************************************************************************************
函数名：func_stkovf_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_7y_CAP 18

typedef struct {
    char data[stkovf_7y_CAP];         /* 有效索引 0..CAP-1 */
    int  len;
} stkovf_7y_Chunk;

/* 填充结构体数据区, 再以别名指针写入边界内位置（结构体为函数内栈变量） */
static int stkovf_7y_fill_chunk(int k) {
    stkovf_7y_Chunk c;
    char *base = c.data;    /* 别名: 指向成员数组首地址 */
    int i;

    for (i = 0; i < stkovf_7y_CAP; i++) {
        base[i] = (char)(i & 0x7f);
    }

    /* 修复: k < CAP 才能保证别名写入仍在数组内 */
    if (0 < k && k < stkovf_7y_CAP) {
        base[k] = 'Z';
    }

    c.len = stkovf_7y_CAP;
    printf("[FILL] d0=%d\n", c.data[0]);
    return c.len;
}

int func_stkovf_7_y(void) {
    int n = stkovf_7y_fill_chunk(stkovf_7y_CAP - 1);   /* 合法下标 */
    printf("[MAIN] len=%d\n", n);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_8n_ROWS 5
#define stkovf_8n_COLS 7

/* 构建矩阵, 随后越界写一整行 */
static int stkovf_8n_build_grid(void) {
    int grid[stkovf_8n_ROWS][stkovf_8n_COLS];
    int (*row)[stkovf_8n_COLS];       /* 行指针别名 */
    int r, c;

    row = grid;
    for (r = 0; r < stkovf_8n_ROWS; r++) {
        for (c = 0; c < stkovf_8n_COLS; c++) {
            row[r][c] = r * stkovf_8n_COLS + c;
        }
    }

    /* 行下标取到 ROWS, 整行落在二维数组之外 */
    for (c = 0; c < stkovf_8n_COLS; c++) {
        row[stkovf_8n_ROWS][c] = 0;  /* 不合规 */
    }

    printf("[GRID] head=%d\n", grid[0][0]);
    return 0;
}

int func_stkovf_8_n(void) {
    return stkovf_8n_build_grid();
}

/*************************************************************************************
函数名：func_stkovf_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_8y_ROWS 5
#define stkovf_8y_COLS 7

/* 构建矩阵, 随后写入最后一行 */
static int stkovf_8y_build_grid(void) {
    int grid[stkovf_8y_ROWS][stkovf_8y_COLS];
    int (*row)[stkovf_8y_COLS];       /* 行指针别名 */
    int r, c;

    row = grid;
    for (r = 0; r < stkovf_8y_ROWS; r++) {
        for (c = 0; c < stkovf_8y_COLS; c++) {
            row[r][c] = r * stkovf_8y_COLS + c;
        }
    }

    /* 修复: 行下标 ROWS-1 为最后一个合法行 */
    for (c = 0; c < stkovf_8y_COLS; c++) {
        row[stkovf_8y_ROWS - 1][c] = 0;
    }

    printf("[GRID] head=%d\n", grid[0][0]);
    return 0;
}

int func_stkovf_8_y(void) {
    return stkovf_8y_build_grid();	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_9n_WIDTH 9

/* 用别名指针填充栈数组, 随后按累加得到的越界下标写哨兵 */
static int stkovf_9n_scatter(int extra) {
    char cells[stkovf_9n_WIDTH];
    char *cur = cells;          /* 别名: 指向栈数组首地址 */
    int pos = stkovf_9n_WIDTH - 1;        /* 合法起点 */
    int i;

    for (i = 0; i < stkovf_9n_WIDTH; i++) {
        cur[i] = (char)(i + 1);
    }

    if (extra > 0) {
        pos += extra;           /* pos 累加后越过数组上界 */
    }

    cur[pos] = '!';  /* 不合规 */

    printf("[SCATTER] head=%d\n", cells[0]);
    return pos;
}

int func_stkovf_9_n(void) {
    int n = stkovf_9n_scatter(4);         /* extra=4, pos 变为 WIDTH+3 */
    printf("[MAIN] pos=%d\n", n);
    return 0;
}

/*************************************************************************************
函数名：func_stkovf_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_9y_WIDTH 9

/* 用别名指针填充栈数组, 随后按校验后的下标写哨兵 */
static int stkovf_9y_scatter(int extra) {
    char cells[stkovf_9y_WIDTH];
    char *cur = cells;          /* 别名: 指向栈数组首地址 */
    int pos = stkovf_9y_WIDTH - 1;        /* 合法起点 */
    int i;

    for (i = 0; i < stkovf_9y_WIDTH; i++) {
        cur[i] = (char)(i + 1);
    }

    if (extra > 0) {
        pos += extra;           /* pos 累加后可能越过数组上界 */
    }

    /* 修复: 写入前校验下标在 [0, WIDTH-1] 内 */
    if (pos >= 0 && pos < stkovf_9y_WIDTH) {
        cur[pos] = '!';
    }

    printf("[SCATTER] head=%d\n", cells[0]);
    return pos;
}

int func_stkovf_9_y(void) {
    int n = stkovf_9y_scatter(4);         /* extra=4, pos 变为 WIDTH+3 */
    printf("[MAIN] pos=%d\n", n);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_10n_ROWS 6

typedef struct {
    long val;
    int  flag;
} stkovf_10n_Rec;

/* 初始化结构体数组, 并以超出元素数的上界继续写入（数组为函数内栈变量） */
static int stkovf_10n_purge(int limit) {
    stkovf_10n_Rec tbl[stkovf_10n_ROWS];
    stkovf_10n_Rec *walk = tbl;        /* 别名指针 */
    int i;
    int hits = 0;

    for (i = 0; i < stkovf_10n_ROWS; i++) {
        walk[i].val = i;
        walk[i].flag = 0;
    }

    /* limit 超出元素个数时, 通过别名继续写入越界元素 */
    for (i = stkovf_10n_ROWS; i < limit; i++) {
        walk[i].val = -1;  /* 不合规 */
        hits++;
    }

    printf("[PURGE] r0=%ld\n", tbl[0].val);
    return hits;
}

int func_stkovf_10_n(void) {
    int n = stkovf_10n_purge(stkovf_10n_ROWS + 2);
    printf("[MAIN] hits=%d\n", n);
    return 0;
}

/*************************************************************************************
函数名：func_stkovf_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_10y_ROWS 6

typedef struct {
    long val;
    int  flag;
} stkovf_10y_Rec;

/* 初始化结构体数组, 清洗上界收敛到元素个数（数组为函数内栈变量） */
static int stkovf_10y_purge(int limit) {
    stkovf_10y_Rec tbl[stkovf_10y_ROWS];
    stkovf_10y_Rec *walk = tbl;        /* 别名指针 */
    int i;
    int hits = 0;

    for (i = 0; i < stkovf_10y_ROWS; i++) {
        walk[i].val = i;
        walk[i].flag = 0;
    }

    /* 修复: limit 超出元素个数时收敛到 ROWS, 循环体不执行 */
    if (limit > stkovf_10y_ROWS) {
        limit = stkovf_10y_ROWS;
    }

    for (i = stkovf_10y_ROWS; i < limit; i++) {
        walk[i].val = -1;
        hits++;
    }

    printf("[PURGE] r0=%ld\n", tbl[0].val);
    return hits;
}

int func_stkovf_10_y(void) {
    int n = stkovf_10y_purge(stkovf_10y_ROWS + 2);
    printf("[MAIN] hits=%d\n", n);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_stkovf_11_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_11n_CAP 8

/* ---------- 第 5 跳: 循环 + 数组差分, 再跨文件进入 helper ---------- */
static int stkovf_11n_L5(int n)
{
    int hist[4];
    int i;
    int diff = 0;

    for (i = 0; i < 4; i++) {
        hist[i] = i * i;
    }
    for (i = 1; i < 4; i++) {
        diff += hist[i] - hist[i - 1];      /* 与 n 无关的旁路计算 */
    }
    printf("[L5] diff=%d\n", diff);
    return stkovf_11n_helper_entry(n);                 /* 第 6 跳: 跨翻译单元 */
}

/* ---------- 第 4 跳: switch 多分支 ---------- */
static int stkovf_11n_L4(int n)
{
    int mode = n % 3;                       /* 只读参与分支选择 */
    int step = 0;

    switch (mode) {
        case 0:  step = 1;  break;
        case 1:  step = 2;  break;
        default: step = 4;  break;
    }
    printf("[L4] mode=%d step=%d\n", mode, step);
    return stkovf_11n_L5(n);
}

/* ---------- 第 3 跳: 局部数组 + 遍历求和 ---------- */
static int stkovf_11n_L3(int n)
{
    int slot[4];
    int i;
    int seen = 0;

    for (i = 0; i < 4; i++) {
        slot[i] = (i + 1) * 3;              /* 与 n 无关的常数填充 */
    }
    for (i = 0; i < 4; i++) {
        seen += slot[i];
    }
    printf("[L3] seen=%d\n", seen);
    return stkovf_11n_L4(n);
}

/* ---------- 第 2 跳: 指针别名 + 只读解引用 ---------- */
static int stkovf_11n_L2(int n)
{
    const int *alias = &n;                  /* 只读别名, 不修改 n */
    int probe = 0;

    if (*alias >= 0) {
        probe = *alias;                     /* 旁路读取, 不影响返回值 */
    }
    printf("[L2] probe=%d\n", probe);
    return stkovf_11n_L3(n);
}

/* ---------- 第 1 跳: 结构体打包上下文 ---------- */
struct stkovf_11n_ctx {
    int  id;
    int  level;
    char tag;
};

static int stkovf_11n_L1(int n)
{
    struct stkovf_11n_ctx c;

    c.id    = n;
    c.level = 1;
    c.tag   = 'L';
    printf("[L1] id=%d level=%d tag=%c\n", c.id, c.level, c.tag);
    return stkovf_11n_L2(n);                           /* n 原样下传, 不走旁路 */
}

int func_stkovf_11_n(void) {
    char workspace[stkovf_11n_CAP];
    int  i;
    int  idx;

    /* 先填充并读取栈数组, 保证缓冲区被真实使用 */
    for (i = 0; i < stkovf_11n_CAP; i++) {
        workspace[i] = (char)('A' + i);
    }

    /* 10 跳跨文件链把 CAP-1=7 放大成 CAP=8, 恰好越过上界一个字节 */
    idx = stkovf_11n_L1(stkovf_11n_CAP - 1);

    workspace[idx] = '\0';                  /* 不合规 */

    printf("[MAIN] head=%c idx=%d\n", workspace[0], idx);
    return 0;
}

/*************************************************************************************
函数名：func_stkovf_11_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define stkovf_11y_CAP 8

/* ---------- 第 5 跳: 循环 + 数组差分, 再跨文件进入 helper ---------- */
static int stkovf_11y_L5(int n)
{
    int hist[4];
    int i;
    int diff = 0;

    for (i = 0; i < 4; i++) {
        hist[i] = i * i;
    }
    for (i = 1; i < 4; i++) {
        diff += hist[i] - hist[i - 1];
    }
    printf("[L5] diff=%d\n", diff);
    return stkovf_11y_helper_entry(n);                 /* 第 6 跳: 跨翻译单元 */
}

/* ---------- 第 4 跳: switch 多分支 ---------- */
static int stkovf_11y_L4(int n)
{
    int mode = n % 3;
    int step = 0;

    switch (mode) {
        case 0:  step = 1;  break;
        case 1:  step = 2;  break;
        default: step = 4;  break;
    }
    printf("[L4] mode=%d step=%d\n", mode, step);
    return stkovf_11y_L5(n);
}

/* ---------- 第 3 跳: 局部数组 + 遍历求和 ---------- */
static int stkovf_11y_L3(int n)
{
    int slot[4];
    int i;
    int seen = 0;

    for (i = 0; i < 4; i++) {
        slot[i] = (i + 1) * 3;
    }
    for (i = 0; i < 4; i++) {
        seen += slot[i];
    }
    printf("[L3] seen=%d\n", seen);
    return stkovf_11y_L4(n);
}

/* ---------- 第 2 跳: 指针别名 + 只读解引用 ---------- */
static int stkovf_11y_L2(int n)
{
    const int *alias = &n;
    int probe = 0;

    if (*alias >= 0) {
        probe = *alias;
    }
    printf("[L2] probe=%d\n", probe);
    return stkovf_11y_L3(n);
}

/* ---------- 第 1 跳: 结构体打包上下文 ---------- */
struct stkovf_11y_ctx {
    int  id;
    int  level;
    char tag;
};

static int stkovf_11y_L1(int n)
{
    struct stkovf_11y_ctx c;

    c.id    = n;
    c.level = 1;
    c.tag   = 'L';
    printf("[L1] id=%d level=%d tag=%c\n", c.id, c.level, c.tag);
    return stkovf_11y_L2(n);
}

int func_stkovf_11_y(void) {
    char workspace[stkovf_11y_CAP];
    int  i;
    int  idx;

    for (i = 0; i < stkovf_11y_CAP; i++) {
        workspace[i] = (char)('A' + i);
    }

    /* 10 跳跨文件链返回的下标已被链尾收敛到合法范围内 */
    idx = stkovf_11y_L1(stkovf_11y_CAP - 1);

    workspace[idx] = '\0';

    printf("[MAIN] head=%c idx=%d\n", workspace[0], idx);
    return 0;	/* 合规 */
}
