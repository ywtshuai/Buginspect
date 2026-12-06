/*************************************************************************************
文件名：improper_arg_offset_1.c
规则号：SAGA IMPROPER_ARG_OFFSET_S
规则描述：不正确的缓冲区参数偏移
级别：——
内容：IMPROPER_ARG_OFFSET_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <string.h>
#include "IMPROPER_ARG_OFFSET_S-3-3.h"

/*************************************************************************************
函数名：func_argoff_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_1n_BUF_SZ 10

/* 从缓冲区参数偏移处读取一个 int */
static int argoff_1n_read_data(char *buffer, int offset) {
    int value;
    value = *((int *)(buffer + offset));  /* 不合规 */
    return value;
}

int func_argoff_1_n(void) {
    char buffer[argoff_1n_BUF_SZ] = {0};
    /* 偏移 12 已越过长度为 10 的缓冲区 */
    printf("[MAIN] value=%d\n", argoff_1n_read_data(buffer, 12));
    return 0;
}

/*************************************************************************************
函数名：func_argoff_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_1y_BUF_SZ 10

/* 从缓冲区参数偏移处读取一个 int */
static int argoff_1y_read_data(char *buffer, int offset) {
    int value = 0;

    /* 修复: 偏移与 int 宽度均需落在缓冲区容量内 */
    if (offset >= 0 && offset + (int)sizeof(int) <= argoff_1y_BUF_SZ) {
        memcpy(&value, buffer + offset, sizeof(int));
    }
    return value;
}

int func_argoff_1_y(void) {
    char buffer[argoff_1y_BUF_SZ] = {0};
    /* 偏移 12 已越过长度为 10 的缓冲区, 合规版本拒绝该读取 */
    printf("[MAIN] value=%d\n", argoff_1y_read_data(buffer, 12));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_2n_BUF_SZ 8

/* 向缓冲区参数偏移处写入一个 int */
static void argoff_2n_write_data(char *buffer, int offset, int value) {
    *((int *)(buffer + offset)) = value;  /* 不合规 */
}

int func_argoff_2_n(void) {
    char buffer[argoff_2n_BUF_SZ] = {0};
    /* 偏移 16 已越过长度为 8 的缓冲区 */
    argoff_2n_write_data(buffer, 16, 0x1234);
    printf("[MAIN] b0=%d\n", buffer[0]);
    return 0;
}

/*************************************************************************************
函数名：func_argoff_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_2y_BUF_SZ 8

/* 向缓冲区参数偏移处写入一个 int */
static void argoff_2y_write_data(char *buffer, int offset, int value) {
    /* 修复: 偏移与 int 宽度均需落在缓冲区容量内 */
    if (offset >= 0 && offset + (int)sizeof(int) <= argoff_2y_BUF_SZ) {
        memcpy(buffer + offset, &value, sizeof(int));
    }
}

int func_argoff_2_y(void) {
    char buffer[argoff_2y_BUF_SZ] = {0};
    /* 偏移 16 已越过长度为 8 的缓冲区, 合规版本拒绝该写入 */
    argoff_2y_write_data(buffer, 16, 0x1234);
    printf("[MAIN] b0=%d\n", buffer[0]);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_3n_CAP 10

/* 按索引读取缓冲区参数 */
static char argoff_3n_get_byte(const char *buffer, int index) {
    return buffer[index];  /* 不合规 */
}

int func_argoff_3_n(void) {
    char buffer[argoff_3n_CAP] = {0};
    /* 索引 15 已越出容量 10 */
    printf("[MAIN] c=%c\n", argoff_3n_get_byte(buffer, 15));
    return 0;
}

/*************************************************************************************
函数名：func_argoff_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_3y_CAP 10

/* 按索引读取缓冲区参数 */
static char argoff_3y_get_byte(const char *buffer, int index) {
    /* 修复: 下标越界时返回安全默认值 */
    if (index < 0 || index >= argoff_3y_CAP) {
        return 0;
    }
    return buffer[index];
}

int func_argoff_3_y(void) {
    char buffer[argoff_3y_CAP] = {0};
    /* 索引 15 已越出容量 10, 合规版本不会读取 */
    printf("[MAIN] c=%c\n", argoff_3y_get_byte(buffer, 15));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_4n_SMALL 4

/* 在缓冲区中定位一个字并读取 */
static int argoff_4n_load_word(void) {
    unsigned char local[argoff_4n_SMALL] = {1, 2, 3, 4};
    unsigned char *base = local;
    int word;

    /* 偏移 8 已越过 4 字节缓冲区 */
    word = *((int *)(base + 8));  /* 不合规 */
    return word;
}

int func_argoff_4_n(void) {
    printf("[MAIN] word=%d\n", argoff_4n_load_word());
    return 0;
}

/*************************************************************************************
函数名：func_argoff_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_4y_SMALL 4

/* 在缓冲区中定位一个字并读取 */
static int argoff_4y_load_word(void) {
    unsigned char local[argoff_4y_SMALL] = {1, 2, 3, 4};
    unsigned char *base = local;
    int word = 0;
    int offset = 8;

    /* 修复: 偏移加 int 宽度必须落在 4 字节缓冲区内, 否则不读取 */
    if (offset >= 0 && offset + (int)sizeof(int) <= argoff_4y_SMALL) {
        memcpy(&word, base + offset, sizeof(int));
    }
    return word;
}

int func_argoff_4_y(void) {
    printf("[MAIN] word=%d\n", argoff_4y_load_word());
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_5n_FIELD 6

/* 按偏移写入缓冲区参数的一个字段 */
static void argoff_5n_set_field(char *buffer, int offset, char value) {
    *(buffer + offset) = value;  /* 不合规 */
}

int func_argoff_5_n(void) {
    char buffer[argoff_5n_FIELD] = {0};
    /* 偏移 FIELD*3 已越过长度为 FIELD 的缓冲区 */
    argoff_5n_set_field(buffer, argoff_5n_FIELD * 3, 'X');
    printf("[MAIN] b0=%d\n", buffer[0]);
    return 0;
}

/*************************************************************************************
函数名：func_argoff_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_5y_FIELD 6

/* 按偏移写入缓冲区参数的一个字段 */
static void argoff_5y_set_field(char *buffer, int offset, char value) {
    /* 修复: 偏移必须落在缓冲区容量内 */
    if (offset >= 0 && offset < argoff_5y_FIELD) {
        *(buffer + offset) = value;
    }
}

int func_argoff_5_y(void) {
    char buffer[argoff_5y_FIELD] = {0};
    /* 偏移 FIELD*3 已越过长度为 FIELD 的缓冲区, 合规版本拒绝写入 */
    argoff_5y_set_field(buffer, argoff_5y_FIELD * 3, 'X');
    printf("[MAIN] b0=%d\n", buffer[0]);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_6n_BUF 12

/* 依据下标计算一个偏移增量 */
static int argoff_6n_step_offset(int step) {
    return step * 3;
}

/* 以合成偏移读取缓冲区参数中的一个 int */
static int argoff_6n_fetch(char *buffer, int base, int step) {
    int off = base + argoff_6n_step_offset(step);     /* 偏移叠加后超出容量 */
    return *((int *)(buffer + off));  /* 不合规 */
}

int func_argoff_6_n(void) {
    char buffer[argoff_6n_BUF] = {0};
    /* base=2, step=6 -> off=20, 越过长度 12 的缓冲区 */
    printf("[MAIN] v=%d\n", argoff_6n_fetch(buffer, 2, 6));
    return 0;
}

/*************************************************************************************
函数名：func_argoff_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_6y_BUF 12

/* 依据下标计算一个偏移增量 */
static int argoff_6y_step_offset(int step) {
    return step * 3;
}

/* 以合成偏移读取缓冲区参数中的一个 int */
static int argoff_6y_fetch(char *buffer, int base, int step) {
    int off = base + argoff_6y_step_offset(step);     /* 偏移叠加 */
    int value = 0;

    /* 修复: 偏移叠加后仍需落在缓冲区容量内才读取 */
    if (off >= 0 && off + (int)sizeof(int) <= argoff_6y_BUF) {
        memcpy(&value, buffer + off, sizeof(int));
    }
    return value;
}

int func_argoff_6_y(void) {
    char buffer[argoff_6y_BUF] = {0};
    /* base=2, step=6 -> off=20, 越过长度 12 的缓冲区, 合规版本拒绝读取 */
    printf("[MAIN] v=%d\n", argoff_6y_fetch(buffer, 2, 6));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_7n_CAP 10

/* 依据模式选择偏移量, 写入缓冲区参数 */
static int argoff_7n_stamp(char *buffer, int low, int high, int mode) {
    int off;
    char *dst = buffer;     /* 别名: 指向缓冲区参数 */

    if (mode == 1) {
        off = high;         /* 选中越界偏移 */
    } else {
        off = low;
    }

    *(dst + off) = 'S';  /* 不合规 */
    return off;
}

int func_argoff_7_n(void) {
    char buffer[argoff_7n_CAP] = {0};
    /* mode=1 时 off=high=CAP+11, 越过长度 10 的缓冲区 */
    int off = argoff_7n_stamp(buffer, 1, argoff_7n_CAP + 11, 1);
    printf("[MAIN] off=%d b0=%d\n", off, buffer[0]);
    return 0;
}

/*************************************************************************************
函数名：func_argoff_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_7y_CAP 10

/* 依据模式选择偏移量, 写入缓冲区参数 */
static int argoff_7y_stamp(char *buffer, int low, int high, int mode) {
    int off;
    char *dst = buffer;     /* 别名: 指向缓冲区参数 */

    if (mode == 1) {
        off = high;
    } else {
        off = low;
    }

    /* 修复: 选中的偏移必须落在缓冲区容量内才写入 */
    if (off >= 0 && off < argoff_7y_CAP) {
        *(dst + off) = 'S';
    }
    return off;
}

int func_argoff_7_y(void) {
    char buffer[argoff_7y_CAP] = {0};
    /* mode=1 时 off=high=CAP+11, 越过长度 10 的缓冲区, 合规版本拒绝写入 */
    int off = argoff_7y_stamp(buffer, 1, argoff_7y_CAP + 11, 1);
    printf("[MAIN] off=%d b0=%d\n", off, buffer[0]);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_8n_TAIL 6

typedef struct {
    char head[8];
    char tail[argoff_8n_TAIL];        /* 有效索引 0..TAIL-1 */
} argoff_8n_Packet;

/* 按选择结果取出成员缓冲区并读取越界元素 */
static char argoff_8n_probe(argoff_8n_Packet *pkt, int use_tail, int index) {
    char *area;

    if (use_tail) {
        area = pkt->tail;   /* 别名: 指向成员缓冲区 */
    } else {
        area = pkt->head;
    }
    return area[index];  /* 不合规 */
}

int func_argoff_8_n(void) {
    argoff_8n_Packet pkt;
    memset(&pkt, 0, sizeof(pkt));
    pkt.head[0] = 'H';
    /* 选择 tail 且 index 越过 TAIL */
    printf("[MAIN] c=%c\n", argoff_8n_probe(&pkt, 1, argoff_8n_TAIL + 5));
    return 0;
}

/*************************************************************************************
函数名：func_argoff_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_8y_TAIL 6
#define argoff_8y_HEAD 8

typedef struct {
    char head[argoff_8y_HEAD];
    char tail[argoff_8y_TAIL];        /* 有效索引 0..TAIL-1 */
} argoff_8y_Packet;

/* 按选择结果取出成员缓冲区并读取校验后的元素 */
static char argoff_8y_probe(argoff_8y_Packet *pkt, int use_tail, int index) {
    char *area;
    int cap;

    if (use_tail) {
        area = pkt->tail;   /* 别名: 指向成员缓冲区 */
        cap = argoff_8y_TAIL;
    } else {
        area = pkt->head;
        cap = argoff_8y_HEAD;
    }

    /* 修复: 下标越界时返回安全默认值 */
    if (index < 0 || index >= cap) {
        return 0;
    }
    return area[index];
}

int func_argoff_8_y(void) {
    argoff_8y_Packet pkt;
    memset(&pkt, 0, sizeof(pkt));
    pkt.head[0] = 'H';
    /* 选择 tail 且 index 越过 TAIL, 合规版本不会读取 */
    printf("[MAIN] c=%c\n", argoff_8y_probe(&pkt, 1, argoff_8y_TAIL + 5));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_9n_ROW 4
#define argoff_9n_COL 4

/* 读取缓冲区参数中第 row 行第 col 列的元素 */
static int argoff_9n_cell_at(char *buffer, int row, int col) {
    int index = row * argoff_9n_COL + col;    /* 合成下标可越过容量 */
    int acc = buffer[0];

    return buffer[index] + acc;  /* 不合规 */
}

int func_argoff_9_n(void) {
    char grid[argoff_9n_ROW * argoff_9n_COL] = {0};
    /* row=3, col=6 -> index=18, 越过容量 16 */
    printf("[MAIN] v=%d\n", argoff_9n_cell_at(grid, 3, 6));
    return 0;
}

/*************************************************************************************
函数名：func_argoff_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_9y_ROW 4
#define argoff_9y_COL 4

/* 读取缓冲区参数中第 row 行第 col 列的元素 */
static int argoff_9y_cell_at(char *buffer, int row, int col) {
    int index = row * argoff_9y_COL + col;    /* 合成下标 */
    int acc = buffer[0];

    /* 修复: 合成下标越界时返回安全值, 不读取 */
    if (index < 0 || index >= argoff_9y_ROW * argoff_9y_COL) {
        return acc;
    }
    return buffer[index] + acc;
}

int func_argoff_9_y(void) {
    char grid[argoff_9y_ROW * argoff_9y_COL] = {0};
    /* row=3, col=6 -> index=18, 越过容量 16, 合规版本不会读取 */
    printf("[MAIN] v=%d\n", argoff_9y_cell_at(grid, 3, 6));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_10n_SPAN 14

/* 依据缩放系数放大偏移并读取一个 int */
static int argoff_10n_fetch_scaled(char *buffer, int unit, int scale) {
    int off;
    int guard = 0;
    char tag;

    off = unit * scale;             /* 偏移被放大越过上界 */
    tag = buffer[0];
    guard += tag;

    return *((int *)(buffer + off)) + guard;  /* 不合规 */
}

int func_argoff_10_n(void) {
    char buffer[argoff_10n_SPAN] = {0};
    /* unit=4, scale=5 -> off=20, 越过长度 14 的缓冲区 */
    printf("[MAIN] v=%d\n", argoff_10n_fetch_scaled(buffer, 4, 5));
    return 0;
}

/*************************************************************************************
函数名：func_argoff_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_10y_SPAN 14

/* 依据缩放系数放大偏移并读取一个 int */
static int argoff_10y_fetch_scaled(char *buffer, int unit, int scale) {
    int off;
    int guard = 0;
    char tag;
    int value = 0;

    off = unit * scale;             /* 偏移被放大 */
    tag = buffer[0];
    guard += tag;

    /* 修复: 放大后的偏移仍需落在缓冲区容量内才读取 */
    if (off >= 0 && off + (int)sizeof(int) <= argoff_10y_SPAN) {
        memcpy(&value, buffer + off, sizeof(int));
    }
    return value + guard;
}

int func_argoff_10_y(void) {
    char buffer[argoff_10y_SPAN] = {0};
    /* unit=4, scale=5 -> off=20, 越过长度 14 的缓冲区, 合规版本拒绝读取 */
    printf("[MAIN] v=%d\n", argoff_10y_fetch_scaled(buffer, 4, 5));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_argoff_11_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define argoff_11n_SPAN 12

/* ---------- 第 5 跳: 循环 + 数组差分, 再跨文件进入 helper ---------- */
static int argoff_11n_L5(int n)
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
    return argoff_11n_helper_entry(n);                 /* 第 6 跳: 跨翻译单元 */
}

/* ---------- 第 4 跳: 指针别名 + 条件只读 ---------- */
static int argoff_11n_L4(int n)
{
    const int *alias = &n;                  /* 只读别名, 不修改 n */
    int probe = 0;

    if (*alias >= 0) {
        probe = *alias;
    }
    printf("[L4] probe=%d\n", probe);
    return argoff_11n_L5(n);
}

/* ---------- 第 3 跳: 局部数组 + 遍历求和 ---------- */
static int argoff_11n_L3(int n)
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
    return argoff_11n_L4(n);
}

/* ---------- 第 2 跳: switch 多分支 ---------- */
static int argoff_11n_L2(int n)
{
    int mode = n % 3;
    int step = 0;

    switch (mode) {
        case 0:  step = 1;  break;
        case 1:  step = 2;  break;
        default: step = 4;  break;
    }
    printf("[L2] mode=%d step=%d\n", mode, step);
    return argoff_11n_L3(n);
}

/* ---------- 第 1 跳: 结构体打包上下文 ---------- */
struct argoff_11n_ctx {
    int  id;
    int  level;
    char tag;
};

static int argoff_11n_L1(int n)
{
    struct argoff_11n_ctx c;

    c.id    = n;
    c.level = 1;
    c.tag   = 'P';
    printf("[L1] id=%d level=%d tag=%c\n", c.id, c.level, c.tag);
    return argoff_11n_L2(n);                           /* n 原样下传, 不走旁路 */
}

/* 以 int 宽度读取缓冲区参数偏移处的一个整数 */
static int argoff_11n_fetch(char *buffer, int off)
{
    char tag;

    tag = buffer[0];
    printf("[FETCH] tag=%d off=%d\n", (int)tag, off);
    /* off 已被调用链放大越过 SPAN 上界, 属于不正确的缓冲区参数偏移 */
    return *((int *)(buffer + off)) + (int)tag;   /* 不合规 */
}

int func_argoff_11_n(void) {
    char buffer[argoff_11n_SPAN];
    int  off;
    int  i;

    /* 先填充缓冲区, 保证其被真实使用 */
    for (i = 0; i < argoff_11n_SPAN; i++) {
        buffer[i] = (char)(i + 1);
    }

    /* 10 跳跨文件链把 SPAN-1=11 放大成 SPAN=12, 偏移正好越过缓冲区末尾 */
    off = argoff_11n_L1(argoff_11n_SPAN - 1);

    printf("[MAIN] v=%d off=%d\n", argoff_11n_fetch(buffer, off), off);
    return 0;
}

/*************************************************************************************
函数名：func_argoff_11_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define argoff_11y_SPAN 12

/* ---------- 第 5 跳: 循环 + 数组差分, 再跨文件进入 helper ---------- */
static int argoff_11y_L5(int n)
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
    return argoff_11y_helper_entry(n);                 /* 第 6 跳: 跨翻译单元 */
}

/* ---------- 第 4 跳: 指针别名 + 条件只读 ---------- */
static int argoff_11y_L4(int n)
{
    const int *alias = &n;
    int probe = 0;

    if (*alias >= 0) {
        probe = *alias;
    }
    printf("[L4] probe=%d\n", probe);
    return argoff_11y_L5(n);
}

/* ---------- 第 3 跳: 局部数组 + 遍历求和 ---------- */
static int argoff_11y_L3(int n)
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
    return argoff_11y_L4(n);
}

/* ---------- 第 2 跳: switch 多分支 ---------- */
static int argoff_11y_L2(int n)
{
    int mode = n % 3;
    int step = 0;

    switch (mode) {
        case 0:  step = 1;  break;
        case 1:  step = 2;  break;
        default: step = 4;  break;
    }
    printf("[L2] mode=%d step=%d\n", mode, step);
    return argoff_11y_L3(n);
}

/* ---------- 第 1 跳: 结构体打包上下文 ---------- */
struct argoff_11y_ctx {
    int  id;
    int  level;
    char tag;
};

static int argoff_11y_L1(int n)
{
    struct argoff_11y_ctx c;

    c.id    = n;
    c.level = 1;
    c.tag   = 'P';
    printf("[L1] id=%d level=%d tag=%c\n", c.id, c.level, c.tag);
    return argoff_11y_L2(n);
}

/* 以 int 宽度读取缓冲区参数偏移处的一个整数 */
static int argoff_11y_fetch(char *buffer, int off)
{
    char tag;

    tag = buffer[0];
    printf("[FETCH] tag=%d off=%d\n", (int)tag, off);
    /* off 已被调用链收敛到缓冲区之内, 属于合法的缓冲区参数偏移 */
    return *((int *)(buffer + off)) + (int)tag;
}

int func_argoff_11_y(void) {
    char buffer[argoff_11y_SPAN];
    int  off;
    int  i;

    for (i = 0; i < argoff_11y_SPAN; i++) {
        buffer[i] = (char)(i + 1);
    }

    /* 10 跳跨文件链返回的偏移已被链尾收敛到合法范围内 */
    off = argoff_11y_L1(argoff_11y_SPAN - 1);

    printf("[MAIN] v=%d off=%d\n", argoff_11y_fetch(buffer, off), off);
    return 0;	/* 合规 */
}
