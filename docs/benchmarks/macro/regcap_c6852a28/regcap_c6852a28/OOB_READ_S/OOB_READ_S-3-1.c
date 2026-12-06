/*************************************************************************************
文件名：oob_read_1.c
规则号：SAGA OOB_READ_S
规则描述：越界读取
级别：——
内容：OOB_READ_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "OOB_READ_S-3-3.h"

/*************************************************************************************
函数名：func_oobr_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_1n_SIZE 10

typedef struct {
    int  values[oobr_1n_SIZE];                  /* 有效索引 0..9 */
    int  count;
} oobr_1n_Container;

int func_oobr_1_n(void) {
    oobr_1n_Container c;
    int i;

    for (i = 0; i < oobr_1n_SIZE; i++) {
        c.values[i] = i * 5;
    }
    c.count = oobr_1n_SIZE;

    printf("[MAIN] count=%d\n", c.count);

    /* 常量下标 10 越界读: 有效范围 0..9 */
    int bad = c.values[10];  /* 不合规 */  /* OOB_READ_S: 常量下标 10 越界读 */

    printf("[MAIN] bad=%d\n", bad);

    return 0;
}

/*************************************************************************************
函数名：func_oobr_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_1y_SIZE 10

typedef struct {
    int  values[oobr_1y_SIZE];                  /* 有效索引 0..9 */
    int  count;
} oobr_1y_Container;

/* 修复: 安全读取, 越界时返回默认值 */
static int oobr_1y_container_get(const oobr_1y_Container *c, int idx, int def) {
    if (idx < 0 || idx >= oobr_1y_SIZE) {       /* 修复: 读取前校验下标 < 容量 */
        return def;
    }
    return c->values[idx];
}

int func_oobr_1_y(void) {
    oobr_1y_Container c;
    int i;

    for (i = 0; i < oobr_1y_SIZE; i++) {
        c.values[i] = i * 5;
    }
    c.count = oobr_1y_SIZE;

    printf("[MAIN] count=%d\n", c.count);

    /* 修复: 读取合法范围内元素 */
    int ok = oobr_1y_container_get(&c, oobr_1y_SIZE - 1, -1);

    printf("[MAIN] ok=%d\n", ok);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
int func_oobr_2_n(void) {
    char text[8];
    strcpy(text, "hello");              /* 实际使用 6 字节 */

    printf("[MAIN] text=%s\n", text);

    /* 下标 12 超出 char[8] 范围 */
    char ch = text[12];  /* 不合规 */   /* OOB_READ_S: 字符串越界读 */

    printf("[MAIN] ch=%c\n", ch);

    return 0;
}

/*************************************************************************************
函数名：func_oobr_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
int func_oobr_2_y(void) {
    char text[8];
    strcpy(text, "hello");              /* 实际使用 6 字节 */

    printf("[MAIN] text=%s\n", text);

    /* 修复: 读取下标限制在缓冲区长度内(以字符串长度为准) */
    int len = (int)strlen(text);
    char ch = '\0';
    if (len > 0) {
        ch = text[len - 1];             /* 修复: 下标合法, 不越界 */
    }

    printf("[MAIN] ch=%c\n", ch);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_3n_LEN 12

int func_oobr_3_n(void) {
    int *block = (int *)malloc(oobr_3n_LEN * sizeof(int));
    if (block == NULL) {
        return -1;
    }

    for (int i = 0; i < oobr_3n_LEN; i++) {
        block[i] = i;
    }

    /* 下标 LEN 超出堆块范围 */
    int bad = block[oobr_3n_LEN];  /* 不合规 */  /* OOB_READ_S: 堆内存越界读 */

    printf("[MAIN] bad=%d\n", bad);

    free(block);
    return 0;
}

/*************************************************************************************
函数名：func_oobr_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_3y_LEN 12

int func_oobr_3_y(void) {
    int *block = (int *)malloc(oobr_3y_LEN * sizeof(int));
    if (block == NULL) {
        return -1;
    }

    for (int i = 0; i < oobr_3y_LEN; i++) {
        block[i] = i;
    }

    /* 修复: 读取最后一个合法元素, 下标 LEN-1 */
    int ok = block[oobr_3y_LEN - 1];

    printf("[MAIN] ok=%d\n", ok);

    free(block);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_4n_ROWS 8

/* 读取指定行首元素 */
static int oobr_4n_read_row(const int *table, int row) {
    return table[row];  /* 不合规 */   /* OOB_READ_S: 变量 row 越界读 */
}

int func_oobr_4_n(void) {
    int table[oobr_4n_ROWS];
    int target = 15;                    /* 变量下标来源: 目标行超出容量 */
    int i;

    for (i = 0; i < oobr_4n_ROWS; i++) {
        table[i] = i * 100;
    }

    int value = oobr_4n_read_row(table, target);

    printf("[MAIN] value=%d\n", value);

    return 0;
}

/*************************************************************************************
函数名：func_oobr_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_4y_ROWS 8

/* 修复: 读取指定行首元素, 越界返回默认值 */
static int oobr_4y_read_row(const int *table, int rows, int row, int def) {
    if (row < 0 || row >= rows) {       /* 修复: 读取前校验下标 < 容量 */
        return def;
    }
    return table[row];
}

int func_oobr_4_y(void) {
    int table[oobr_4y_ROWS];
    int target = 15;                    /* 变量下标来源: 目标行超出容量 */
    int i;

    for (i = 0; i < oobr_4y_ROWS; i++) {
        table[i] = i * 100;
    }

    int value = oobr_4y_read_row(table, oobr_4y_ROWS, target, -1);

    printf("[MAIN] value=%d\n", value);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_5n_NUM 6

int func_oobr_5_n(void) {
    int arr[oobr_5n_NUM];
    int sum = 0;
    int i;

    for (i = 0; i < oobr_5n_NUM; i++) {
        arr[i] = i + 1;
    }

    /* off-by-one: i <= NUM 导致读取 arr[NUM] 越界 */
    for (i = 0; i <= oobr_5n_NUM; i++) {
        sum += arr[i];  /* 不合规 */   /* OOB_READ_S: i==NUM 越界读 */
    }

    printf("[MAIN] sum=%d\n", sum);

    return 0;
}

/*************************************************************************************
函数名：func_oobr_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_5y_NUM 6

int func_oobr_5_y(void) {
    int arr[oobr_5y_NUM];
    int sum = 0;
    int i;

    for (i = 0; i < oobr_5y_NUM; i++) {
        arr[i] = i + 1;
    }

    /* 修复: 上界用 <, 仅读取 arr[0..NUM-1] */
    for (i = 0; i < oobr_5y_NUM; i++) {
        sum += arr[i];
    }

    printf("[MAIN] sum=%d\n", sum);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_6n_ROWS 4
#define oobr_6n_COLS 5

/* 对 rows 行二维数组求和: 行循环取 <= rows 造成末行越界读 */
static long oobr_6n_sum_rows(const int (*grid)[oobr_6n_COLS], int rows) {
    long total = 0;
    int  r;
    int  c;

    for (r = 0; r <= rows; r++) {       /* r 可达 rows -> 行越界读 */
        for (c = 0; c < oobr_6n_COLS; c++) {
            total += grid[r][c];  /* 不合规 */  /* OOB_READ_S: r==ROWS 行越界读 */
        }
    }
    return total;
}

int func_oobr_6_n(void) {
    int  grid[oobr_6n_ROWS][oobr_6n_COLS];
    long total;
    int  r;
    int  c;

    for (r = 0; r < oobr_6n_ROWS; r++) {
        for (c = 0; c < oobr_6n_COLS; c++) {
            grid[r][c] = r + c;
        }
    }

    total = oobr_6n_sum_rows(grid, oobr_6n_ROWS);

    printf("[MAIN] total=%ld\n", total);

    return 0;
}

/*************************************************************************************
函数名：func_oobr_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_6y_ROWS 4
#define oobr_6y_COLS 5

/* 对 rows 行二维数组求和 */
static long oobr_6y_sum_rows(const int (*grid)[oobr_6y_COLS], int rows) {
    long total = 0;
    int  r;
    int  c;

    for (r = 0; r < rows; r++) {        /* 修复: 上界用 < */
        for (c = 0; c < oobr_6y_COLS; c++) {
            total += grid[r][c];
        }
    }
    return total;
}

int func_oobr_6_y(void) {
    int  grid[oobr_6y_ROWS][oobr_6y_COLS];
    long total;
    int  r;
    int  c;

    for (r = 0; r < oobr_6y_ROWS; r++) {
        for (c = 0; c < oobr_6y_COLS; c++) {
            grid[r][c] = r + c;
        }
    }

    total = oobr_6y_sum_rows(grid, oobr_6y_ROWS);

    printf("[MAIN] total=%ld\n", total);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_7n_N 6

/* 最内层: 累加 0..n 共 n+1 个元素, 末元素越界读 */
static int oobr_7n_reduce_inner(const int *src, int n) {
    int acc = 0;
    int i;

    for (i = 0; i <= n; i++) {          /* i 可达 n -> 越界读一格 */
        acc += src[i];  /* 不合规 */   /* OOB_READ_S: i==n 越界读 */
    }
    return acc;
}

/* 中间层: 建立只读别名指针后继续向下传递 */
static int oobr_7n_reduce_outer(const int *src, int n) {
    const int *alias = src;             /* 别名指针 */

    return oobr_7n_reduce_inner(alias, n);
}

int func_oobr_7_n(void) {
    int *heap = (int *)malloc(oobr_7n_N * sizeof(int));
    int  i;
    int  acc;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < oobr_7n_N; i++) {
        heap[i] = i + 1;
    }

    acc = oobr_7n_reduce_outer(heap, oobr_7n_N);

    printf("[MAIN] acc=%d\n", acc);

    free(heap);
    return 0;
}

/*************************************************************************************
函数名：func_oobr_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_7y_N 6

/* 最内层: 累加 n 个元素 */
static int oobr_7y_reduce_inner(const int *src, int n) {
    int acc = 0;
    int i;

    for (i = 0; i < n; i++) {           /* 修复: 上界用 < */
        acc += src[i];
    }
    return acc;
}

/* 中间层: 建立只读别名指针后继续向下传递 */
static int oobr_7y_reduce_outer(const int *src, int n) {
    const int *alias = src;             /* 别名指针 */

    return oobr_7y_reduce_inner(alias, n);
}

int func_oobr_7_y(void) {
    int *heap = (int *)malloc(oobr_7y_N * sizeof(int));
    int  i;
    int  acc;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < oobr_7y_N; i++) {
        heap[i] = i + 1;
    }

    acc = oobr_7y_reduce_outer(heap, oobr_7y_N);

    printf("[MAIN] acc=%d\n", acc);

    free(heap);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_8n_SEG 5

typedef struct {
    int seg[oobr_8n_SEG];                       /* 有效索引 0..4 */
    int total;
} oobr_8n_Store;

/* 读取"第 SEG 个"元素: 常量下标越界读 */
static int oobr_8n_read_edge(const oobr_8n_Store *s) {
    return s->seg[oobr_8n_SEG];  /* 不合规 */  /* OOB_READ_S: 常量下标 SEG 越界读 */
}

int func_oobr_8_n(void) {
    oobr_8n_Store st;
    int   i;
    int   edge;

    memset(&st, 0, sizeof(st));
    for (i = 0; i < oobr_8n_SEG; i++) {
        st.seg[i] = (i + 1) * 10;
        st.total += st.seg[i];
    }

    edge = oobr_8n_read_edge(&st);

    printf("[MAIN] total=%d edge=%d seg0=%d\n", st.total, edge, st.seg[0]);

    return 0;
}

/*************************************************************************************
函数名：func_oobr_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_8y_SEG 5

typedef struct {
    int seg[oobr_8y_SEG];                       /* 有效索引 0..4 */
    int total;
} oobr_8y_Store;

/* 读取"最后一个"元素: 下标使用最大合法值 SEG-1 */
static int oobr_8y_read_edge(const oobr_8y_Store *s) {
    return s->seg[oobr_8y_SEG - 1];             /* 修复: 下标 < SEG, 不越界 */
}

int func_oobr_8_y(void) {
    oobr_8y_Store st;
    int   i;
    int   edge;

    memset(&st, 0, sizeof(st));
    for (i = 0; i < oobr_8y_SEG; i++) {
        st.seg[i] = (i + 1) * 10;
        st.total += st.seg[i];
    }

    edge = oobr_8y_read_edge(&st);

    printf("[MAIN] total=%d edge=%d seg0=%d\n", st.total, edge, st.seg[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_9n_ROWS 3
#define oobr_9n_COLS 4

static int g_table[oobr_9n_ROWS][oobr_9n_COLS];         /* 全局二维数组 */

/* 填充全局二维数组 */
static void oobr_9n_build(void) {
    int i;
    int j;

    for (i = 0; i < oobr_9n_ROWS; i++) {
        for (j = 0; j < oobr_9n_COLS; j++) {
            g_table[i][j] = i * oobr_9n_COLS + j;
        }
    }
}

/* 建立行指针别名并读取"第 ROWS 行": 行下标越界读 */
static int oobr_9n_probe_beyond(void) {
    int (*rows)[oobr_9n_COLS] = g_table;        /* 行指针别名 */
    int total = 0;
    int c;

    for (c = 0; c < oobr_9n_COLS; c += 1) {
        total += rows[oobr_9n_ROWS][c];  /* 不合规 */  /* OOB_READ_S: 行下标 ROWS 越界读 */
    }
    return total;
}

int func_oobr_9_n(void) {
    int bad;

    oobr_9n_build();
    bad = oobr_9n_probe_beyond();

    printf("[MAIN] bad=%d corner=%d\n", bad, g_table[oobr_9n_ROWS - 1][oobr_9n_COLS - 1]);

    return 0;
}

/*************************************************************************************
函数名：func_oobr_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_9y_ROWS 3
#define oobr_9y_COLS 4

static int g_table[oobr_9y_ROWS][oobr_9y_COLS];         /* 全局二维数组 */

/* 填充全局二维数组 */
static void oobr_9y_build(void) {
    int i;
    int j;

    for (i = 0; i < oobr_9y_ROWS; i++) {
        for (j = 0; j < oobr_9y_COLS; j++) {
            g_table[i][j] = i * oobr_9y_COLS + j;
        }
    }
}

/* 建立行指针别名并读取最后一行: 行下标 ROWS-1 */
static int oobr_9y_probe_beyond(void) {
    int (*rows)[oobr_9y_COLS] = g_table;        /* 行指针别名 */
    int total = 0;
    int c;

    for (c = 0; c < oobr_9y_COLS; c += 1) {
        total += rows[oobr_9y_ROWS - 1][c];     /* 修复: 行下标 < ROWS, 不越界 */
    }
    return total;
}

int func_oobr_9_y(void) {
    int last;

    oobr_9y_build();
    last = oobr_9y_probe_beyond();

    printf("[MAIN] last=%d corner=%d\n", last, g_table[oobr_9y_ROWS - 1][oobr_9y_COLS - 1]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define oobr_10n_CNT 4

typedef struct {
    int id;
    int score;
} oobr_10n_Record;

/* 读取指定记录分值: 下标在分支中被顶到越界常量 */
static int oobr_10n_read_score(const oobr_10n_Record *recs, int idx) {
    if (idx >= oobr_10n_CNT - 1) {
        idx = oobr_10n_CNT;                      /* 条件分支把下标顶到越界常量 */
    }
    return recs[idx].score;  /* 不合规 */  /* OOB_READ_S: idx==CNT 越界读 */
}

int func_oobr_10_n(void) {
    oobr_10n_Record *recs = (oobr_10n_Record *)malloc(oobr_10n_CNT * sizeof(oobr_10n_Record));
    int     i;
    int     score;

    if (recs == NULL) {
        return -1;
    }

    memset(recs, 0, oobr_10n_CNT * sizeof(oobr_10n_Record));
    for (i = 0; i < oobr_10n_CNT; i++) {
        recs[i].id = i;
        recs[i].score = (i + 1) * 5;
    }

    score = oobr_10n_read_score(recs, oobr_10n_CNT - 1);  /* 传入 CNT-1 触发分支 */

    printf("[MAIN] score=%d id0=%d\n", score, recs[0].id);

    free(recs);
    return 0;
}

/*************************************************************************************
函数名：func_oobr_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define oobr_10y_CNT 4

typedef struct {
    int id;
    int score;
} oobr_10y_Record;

/* 读取指定记录分值: 下标越界时钳制到合法范围 */
static int oobr_10y_read_score(const oobr_10y_Record *recs, int idx) {
    if (idx >= oobr_10y_CNT) {
        idx = oobr_10y_CNT - 1;                  /* 修复: 钳制到最大合法下标 */
    }
    if (idx < 0) {
        idx = 0;                        /* 修复: 钳制到最小合法下标 */
    }
    return recs[idx].score;             /* 修复: idx 合法, 不越界 */
}

int func_oobr_10_y(void) {
    oobr_10y_Record *recs = (oobr_10y_Record *)malloc(oobr_10y_CNT * sizeof(oobr_10y_Record));
    int     i;
    int     score;

    if (recs == NULL) {
        return -1;
    }

    memset(recs, 0, oobr_10y_CNT * sizeof(oobr_10y_Record));
    for (i = 0; i < oobr_10y_CNT; i++) {
        recs[i].id = i;
        recs[i].score = (i + 1) * 5;
    }

    score = oobr_10y_read_score(recs, oobr_10y_CNT - 1);

    printf("[MAIN] score=%d id0=%d\n", score, recs[0].id);

    free(recs);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_11_n
合规性：不合规
用例描述：OOB_READ_S case_011 bad
**************************************************************************************/
/* ---- 直接数组越界读取: 必定触发 OOB_READ_S ---- */

#define oobr_11n_BUF_SIZE 10

/*
 * process_value - 处理读到的越界值
 * 模拟越界读取数据后的消费层
 */
static int oobr_11n_process_value(int val) {
    return val * 3 - 5;
}

int func_oobr_11_n(void) {
    /* 缓冲区定义点: int[10], 有效索引 0..9 */
    int arr[oobr_11n_BUF_SIZE];

    /* 初始化: 填充合法范围数据 */
    for (int i = 0; i < oobr_11n_BUF_SIZE; i++) {
        arr[i] = i * 10;
    }

    /*
     * 越界读取点(SINK): 直接使用常量索引 10 读取数组
     * arr 有效索引为 0..9, arr[10] 超出缓冲区边界
     * 必定触发, 不依赖外部输入
     */
    int x = arr[10];  /* OOB_READ_S: 索引10超出 int[10] 范围 */  /* 不合规 */

    int result = oobr_11n_process_value(x);
    printf("[MAIN] arr[10]=%d, result=%d\n", x, result);
    return 0;
}

/*************************************************************************************
函数名：func_oobr_11_y
合规性：合规
用例描述：OOB_READ_S case_011 good
**************************************************************************************/
/* ---- 合规数组读取: 不触发 OOB_READ_S ---- */

#define oobr_11y_BUF_SIZE 10

/*
 * process_value - 处理读到的值
 * 模拟读取数据后的消费层
 */
static int oobr_11y_process_value(int val) {
    return val * 3 - 5;
}

int func_oobr_11_y(void) {
    /* 缓冲区定义点: int[10], 有效索引 0..9 */
    int arr[oobr_11y_BUF_SIZE];

    /* 初始化: 填充合法范围数据 */
    for (int i = 0; i < oobr_11y_BUF_SIZE; i++) {
        arr[i] = i * 10;
    }

    /* 修复: 读取最后一个合法元素 arr[9], 下标 < BUF_SIZE */
    int x = arr[oobr_11y_BUF_SIZE - 1];

    int result = oobr_11y_process_value(x);
    printf("[MAIN] arr[9]=%d, result=%d\n", x, result);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_12_n
合规性：不合规
用例描述：OOB_READ_S case_012 bad
**************************************************************************************/
/* ---- 循环 off-by-one 越界读取: 必定触发 OOB_READ_S ---- */

#define oobr_12n_BUF_SIZE 10

int func_oobr_12_n(void) {
    /* 缓冲区定义点: int[10], 有效索引 0..9 */
    int arr[oobr_12n_BUF_SIZE];

    /* 初始化: 填充 1..10 */
    for (int i = 0; i < oobr_12n_BUF_SIZE; i++) {
        arr[i] = i + 1;
    }

    int sum = 0;
    /*
     * 越界读取点(SINK): i==10 时 arr[10] 越界读取
     * off-by-one: i <= BUF_SIZE 导致最后一次迭代读取 arr[10]
     */
    for (int i = 0; i <= oobr_12n_BUF_SIZE; i++) {
        sum += arr[i];  /* OOB_READ_S: i==10 时越界读取 */  /* 不合规 */
    }

    printf("[MAIN] Total sum: %d\n", sum);
    return 0;
}

/*************************************************************************************
函数名：func_oobr_12_y
合规性：合规
用例描述：OOB_READ_S case_012 good
**************************************************************************************/
/* ---- 循环合规读取: 不触发 OOB_READ_S ---- */

#define oobr_12y_BUF_SIZE 10

int func_oobr_12_y(void) {
    /* 缓冲区定义点: int[10], 有效索引 0..9 */
    int arr[oobr_12y_BUF_SIZE];

    /* 初始化: 填充 1..10 */
    for (int i = 0; i < oobr_12y_BUF_SIZE; i++) {
        arr[i] = i + 1;
    }

    int sum = 0;
    /* 修复: 循环上界改为 < BUF_SIZE, 只读取 arr[0..9] */
    for (int i = 0; i < oobr_12y_BUF_SIZE; i++) {
        sum += arr[i];
    }

    printf("[MAIN] Total sum: %d\n", sum);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_13_n
合规性：不合规
用例描述：OOB_READ_S case_013 bad
**************************************************************************************/
/* ---- 结构体数组 + 循环越界读取: argv[1] 控制 OOB_READ_S ---- */

#define oobr_13n_BUF_SIZE 10

/* 数据块结构体: 包含固定大小数组 */
typedef struct {
    int data[oobr_13n_BUF_SIZE];  /* 缓冲区定义点: int[10], 索引 0..9 */
    int length;
} oobr_13n_DataBlock;

int func_oobr_13_n(void) {
    static volatile int oobr_13n_argc_seed;
    int argc = oobr_13n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    oobr_13n_DataBlock block;
    block.length = oobr_13n_BUF_SIZE;

    /* 初始化数据块 (填充 1..10) */
    for (int i = 0; i < oobr_13n_BUF_SIZE; i++) {
        block.data[i] = i + 1;
    }

    /*
     * 条件触发: argv[1] 决定 check_len
     * - 无参数或 argv[1] != "1": len=BUF_SIZE-1, 安全
     * - argv[1] == "1": len=BUF_SIZE, off-by-one 越界读取
     */
    int len = oobr_13n_BUF_SIZE - 1;  /* 默认安全 */
    if (argc > 1 && argv[1][0] == '1') {
        len = oobr_13n_BUF_SIZE;  /* 越界, 循环会读取 data[10] */
    }

    printf("[MAIN] Verify length: %d (BUF_SIZE=%d)\n", len, oobr_13n_BUF_SIZE);

    /*
     * 越界读取点(SINK): i==10 时 block.data[10] 越界读取
     */
    int sum = 0;
    for (int i = 0; i <= len; i++) {
        sum += block.data[i];  /* OOB_READ_S: i==10 越界 */  /* 不合规 */
    }

    printf("[MAIN] Checksum: %d\n", sum);
    return 0;
}

/*************************************************************************************
函数名：func_oobr_13_y
合规性：合规
用例描述：OOB_READ_S case_013 good
**************************************************************************************/
/* ---- 结构体数组 + 循环合规读取: argv[1] 不再影响上界合法性 ---- */

#define oobr_13y_BUF_SIZE 10

/* 数据块结构体: 包含固定大小数组 */
typedef struct {
    int data[oobr_13y_BUF_SIZE];  /* 缓冲区定义点: int[10], 索引 0..9 */
    int length;
} oobr_13y_DataBlock;

int func_oobr_13_y(void) {
    static volatile int oobr_13y_argc_seed;
    int argc = oobr_13y_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    oobr_13y_DataBlock block;
    block.length = oobr_13y_BUF_SIZE;

    /* 初始化数据块 (填充 1..10) */
    for (int i = 0; i < oobr_13y_BUF_SIZE; i++) {
        block.data[i] = i + 1;
    }

    /*
     * 条件分支仍由 argv[1] 控制使用的循环上界
     * - 默认 len = BUF_SIZE-1(最大合法下标)
     * - argv[1] == "1" 时请求覆盖整个缓冲区, 上界仍钳制为 BUF_SIZE-1
     */
    int len = oobr_13y_BUF_SIZE - 1;  /* 默认安全 */
    if (argc > 1 && argv[1][0] == '1') {
        len = oobr_13y_BUF_SIZE - 1;  /* 修复: 最大合法下标为 BUF_SIZE-1 */
    }

    printf("[MAIN] Verify length: %d (BUF_SIZE=%d)\n", len, oobr_13y_BUF_SIZE);

    /* 修复: 读取下标不超过 len, 且 len <= BUF_SIZE-1 */
    int sum = 0;
    for (int i = 0; i <= len; i++) {
        sum += block.data[i];
    }

    printf("[MAIN] Checksum: %d\n", sum);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_oobr_14_n
合规性：不合规
用例描述：case_014: 缓冲区溢出(读) —— 跨文件 10 跳调用链产生的越界下标
**************************************************************************************/
#define oobr_14n_CAP 10

/* 中间层使用的结构体: 仅用于制造真实数据操作 */
struct oobr_14n_packet {
    int seq;
    int len;
};

/* ---- 第 5 跳: 条件分支, 随后跨文件调用 helper_entry ---- */
static int oobr_14n_L5(int n) {
    int flag = 0;

    if (n > 0) {
        flag = 1;
    }
    printf("[L5] flag=%d n=%d\n", flag, n);

    return oobr_14n_helper_entry(n);
}

/* ---- 第 4 跳: 循环累加噪音, 累加值不参与返回值 ---- */
static int oobr_14n_L4(int n) {
    int i;
    int sum = 0;

    for (i = 0; i < 4; i++) {
        sum += i;
    }
    printf("[L4] sum=%d n=%d\n", sum, n);

    return oobr_14n_L5(n);
}

/* ---- 第 3 跳: 数组填充并读出, 返回值仍直接用 n ---- */
static int oobr_14n_L3(int n) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i * 2;
    }
    printf("[L3] tmp[2]=%d n=%d\n", tmp[2], n);

    return oobr_14n_L4(n);
}

/* ---- 第 2 跳: 结构体读写, n 不经结构体往返 ---- */
static int oobr_14n_L2(int n) {
    struct oobr_14n_packet pk;

    pk.seq = n;
    pk.len = n * 2;
    printf("[L2] seq=%d len=%d\n", pk.seq, pk.len);

    return oobr_14n_L3(n);
}

/* ---- 第 1 跳: 指针别名只读解引用 + 独立条件分支 ---- */
static int oobr_14n_L1(int n) {
    const int *p = &n;
    int marker = 0;

    if (marker == 0) {
        marker = 1;
    }
    printf("[L1] marker=%d probe=%d\n", marker, *p);

    return oobr_14n_L2(n);
}

int func_oobr_14_n(void) {
    int arr[oobr_14n_CAP];
    int i;
    int idx;
    int v;

    /* 正常填充并读用一次, 避免无用变量告警 */
    for (i = 0; i < oobr_14n_CAP; i++) {
        arr[i] = i * 2;
    }
    printf("[case_014] arr[0]=%d arr[9]=%d\n", arr[0], arr[oobr_14n_CAP - 1]);

    /* ==== SINK: 跨文件 10 跳链回传的越界下标直接作下标读取 ==== */
    idx = oobr_14n_L1(9);            /* 10 跳后返回 10, 超出 0..9 */
    v = arr[idx];  /* 不合规 */  /* OOB_READ_S: 索引 10 越界读 int[10] */
    /* ==== END SINK ==== */

    printf("[case_014] v=%d\n", v);
    return 0;
}

/*************************************************************************************
函数名：func_oobr_14_y
合规性：合规
用例描述：case_014 合规样例: 同样跨文件 10 跳调用链, 链尾把下标约束在有效范围内
**************************************************************************************/
#define oobr_14y_CAP 10

/* 中间层使用的结构体: 仅用于制造真实数据操作 */
struct oobr_14y_packet {
    int seq;
    int len;
};

/* ---- 第 5 跳: 条件分支, 随后跨文件调用 helper_entry ---- */
static int oobr_14y_L5(int n) {
    int flag = 0;

    if (n > 0) {
        flag = 1;
    }
    printf("[L5] flag=%d n=%d\n", flag, n);

    return oobr_14y_helper_entry(n);
}

/* ---- 第 4 跳: 循环累加噪音, 累加值不参与返回值 ---- */
static int oobr_14y_L4(int n) {
    int i;
    int sum = 0;

    for (i = 0; i < 4; i++) {
        sum += i;
    }
    printf("[L4] sum=%d n=%d\n", sum, n);

    return oobr_14y_L5(n);
}

/* ---- 第 3 跳: 数组填充并读出, 返回值仍直接用 n ---- */
static int oobr_14y_L3(int n) {
    int tmp[3];
    int i;

    for (i = 0; i < 3; i++) {
        tmp[i] = i * 2;
    }
    printf("[L3] tmp[2]=%d n=%d\n", tmp[2], n);

    return oobr_14y_L4(n);
}

/* ---- 第 2 跳: 结构体读写, n 不经结构体往返 ---- */
static int oobr_14y_L2(int n) {
    struct oobr_14y_packet pk;

    pk.seq = n;
    pk.len = n * 2;
    printf("[L2] seq=%d len=%d\n", pk.seq, pk.len);

    return oobr_14y_L3(n);
}

/* ---- 第 1 跳: 指针别名只读解引用 + 独立条件分支 ---- */
static int oobr_14y_L1(int n) {
    const int *p = &n;
    int marker = 0;

    if (marker == 0) {
        marker = 1;
    }
    printf("[L1] marker=%d probe=%d\n", marker, *p);

    return oobr_14y_L2(n);
}

int func_oobr_14_y(void) {
    int arr[oobr_14y_CAP];
    int i;
    int idx;
    int v;

    for (i = 0; i < oobr_14y_CAP; i++) {
        arr[i] = i * 2;
    }
    printf("[case_014] arr[0]=%d arr[9]=%d\n", arr[0], arr[oobr_14y_CAP - 1]);

    /* 合规: 链尾已把下标约束在 0..9 (返回 9), 不会越界 */
    idx = oobr_14y_L1(9);
    v = arr[idx];

    printf("[case_014] v=%d\n", v);
    return 0;	/* 合规 */
}
