/*************************************************************************************
文件名：heap_overflow_1.c
规则号：SAGA HEAP_OVERFLOW_S
规则描述：堆写入向上溢出
级别：——
内容：HEAP_OVERFLOW_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "HEAP_OVERFLOW_S-3-3.h"

/*************************************************************************************
函数名：func_heapovf_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_1n_CAP 16

/* 填充堆缓冲区, 循环边界多写一格 */
static int heapovf_1n_fill_heap(void) {
    char *heap = (char *)malloc(heapovf_1n_CAP);
    int i;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i <= heapovf_1n_CAP; i++) {    /* off-by-one: i 可达 CAP */
        heap[i] = (char)i;  /* 不合规 */
    }

    printf("[FILL] first=%d\n", heap[0]);
    free(heap);
    return 0;
}

int func_heapovf_1_n(void) {
    return heapovf_1n_fill_heap();
}

/*************************************************************************************
函数名：func_heapovf_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_1y_CAP 16

/* 填充堆缓冲区, 循环边界修正为不含容量本身 */
static int heapovf_1y_fill_heap(void) {
    char *heap = (char *)malloc(heapovf_1y_CAP);
    int i;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < heapovf_1y_CAP; i++) {     /* 修复: i 最大为 CAP-1 */
        heap[i] = (char)i;
    }

    printf("[FILL] first=%d\n", heap[0]);
    free(heap);
    return 0;
}

int func_heapovf_1_y(void) {
    return heapovf_1y_fill_heap();	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_2n_SZ 16

static int heapovf_2n_get_value(void)
{
    static volatile int heapovf_2n_heapovf_2n_get_value_seed;
    return (int)heapovf_2n_heapovf_2n_get_value_seed;
}

/* 依据外部索引写入堆缓冲区 */
static int heapovf_2n_store_heap(void) {
    int i;
    char *b = (char *)malloc(heapovf_2n_SZ + heapovf_2n_SZ);

    if (b == NULL) {
        return -1;
    }
    i = heapovf_2n_get_value();

    /* 条件 i <= SZ + SZ 意味着 i 可能取到 SZ + SZ, 此时溢出 */
    if (i >= 0 && i <= heapovf_2n_SZ + heapovf_2n_SZ) {
        b[i] = 1;  /* 不合规 */
    }

    free(b);
    return 0;
}

int func_heapovf_2_n(void) {
    return heapovf_2n_store_heap();
}

/*************************************************************************************
函数名：func_heapovf_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_2y_SZ 16

static int heapovf_2y_get_value(void)
{
    static volatile int heapovf_2y_heapovf_2y_get_value_seed;
    return (int)heapovf_2y_heapovf_2y_get_value_seed;
}

/* 依据外部索引写入堆缓冲区 */
static int heapovf_2y_store_heap(void) {
    int i;
    char *b = (char *)malloc(heapovf_2y_SZ + heapovf_2y_SZ);

    if (b == NULL) {
        return -1;
    }
    i = heapovf_2y_get_value();

    /* 修复: i < SZ + SZ 时下标才在申请范围内 */
    if (i >= 0 && i < heapovf_2y_SZ + heapovf_2y_SZ) {
        b[i] = 1;
    }

    free(b);
    return 0;
}

int func_heapovf_2_y(void) {
    return heapovf_2y_store_heap();	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_3n_COUNT 8

typedef struct {
    int  id;
    char tag;
} heapovf_3n_Node;

/* 申请节点数组并追加一个越界节点（malloc 与越界写同函数） */
static int heapovf_3n_init_nodes(void) {
    heapovf_3n_Node *nodes = (heapovf_3n_Node *)malloc(heapovf_3n_COUNT * sizeof(heapovf_3n_Node));
    int i;
    if (nodes == NULL) {
        return -1;
    }
    for (i = 0; i < heapovf_3n_COUNT; i++) {
        nodes[i].id = i;
        nodes[i].tag = (char)i;
    }
    /* 常量下标 COUNT 落在申请范围之外 */
    nodes[heapovf_3n_COUNT].id = -1;  /* 不合规 */
    printf("[INIT] node0=%d\n", nodes[0].id);
    free(nodes);
    return 0;
}

int func_heapovf_3_n(void) {
    return heapovf_3n_init_nodes();
}

/*************************************************************************************
函数名：func_heapovf_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_3y_COUNT 8

typedef struct {
    int  id;
    char tag;
} heapovf_3y_Node;

/* 申请节点数组并更新最后一个节点（malloc 与写同函数） */
static int heapovf_3y_init_nodes(void) {
    heapovf_3y_Node *nodes = (heapovf_3y_Node *)malloc(heapovf_3y_COUNT * sizeof(heapovf_3y_Node));
    int i;
    if (nodes == NULL) {
        return -1;
    }
    for (i = 0; i < heapovf_3y_COUNT; i++) {
        nodes[i].id = i;
        nodes[i].tag = (char)i;
    }
    /* 修复: 常量下标 COUNT-1 为最后一个申请到的元素 */
    nodes[heapovf_3y_COUNT - 1].id = -1;
    printf("[INIT] node0=%d\n", nodes[0].id);
    free(nodes);
    return 0;
}

int func_heapovf_3_y(void) {
    return heapovf_3y_init_nodes();	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_4n_SLOTS 10

/* 向堆数组写 count 个元素 */
static int heapovf_4n_fill_slots(int count) {
    int *slots = (int *)malloc(heapovf_4n_SLOTS * sizeof(int));
    int i;

    if (slots == NULL) {
        return -1;
    }

    /* count 大于申请元素数时向堆上界之外写入 */
    for (i = 0; i < count; i++) {
        slots[i] = i;  /* 不合规 */
    }

    free(slots);
    return 0;
}

int func_heapovf_4_n(void) {
    /* 传入元素数超出申请量 5 个 */
    return heapovf_4n_fill_slots(heapovf_4n_SLOTS + 5);
}

/*************************************************************************************
函数名：func_heapovf_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_4y_SLOTS 10

/* 向堆数组写 count 个元素 */
static int heapovf_4y_fill_slots(int count) {
    int *slots = (int *)malloc(heapovf_4y_SLOTS * sizeof(int));
    int i;

    if (slots == NULL) {
        return -1;
    }

    /* 修复: 入参上界收敛到申请元素数 */
    if (count > heapovf_4y_SLOTS) {
        count = heapovf_4y_SLOTS;
    }
    if (count < 0) {
        count = 0;
    }

    for (i = 0; i < count; i++) {
        slots[i] = i;
    }

    free(slots);
    return 0;
}

int func_heapovf_4_y(void) {
    /* 传入元素数超出申请量 5 个 */
    return heapovf_4y_fill_slots(heapovf_4y_SLOTS + 5);	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_5n_SPAN 12

/* 依据运行期分支推进下标后写入堆缓冲区 */
static int heapovf_5n_advance_and_write(void) {
    int *heap = (int *)malloc(heapovf_5n_SPAN * sizeof(int));
    int index = heapovf_5n_SPAN - 2;       /* 初始合法 */
    int grow = 1;

    if (heap == NULL) {
        return -1;
    }

    if (grow) {
        index += 5;             /* index 变为 SPAN + 3, 超出容量 */
    }

    heap[index] = 42;  /* 不合规 */

    free(heap);
    return 0;
}

int func_heapovf_5_n(void) {
    return heapovf_5n_advance_and_write();
}

/*************************************************************************************
函数名：func_heapovf_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_5y_SPAN 12

/* 依据运行期分支推进下标后写入堆缓冲区 */
static int heapovf_5y_advance_and_write(void) {
    int *heap = (int *)malloc(heapovf_5y_SPAN * sizeof(int));
    int index = heapovf_5y_SPAN - 2;       /* 初始合法 */
    int grow = 1;

    if (heap == NULL) {
        return -1;
    }

    if (grow) {
        index += 5;             /* index 变为 SPAN + 3, 超出容量 */
    }

    /* 修复: 写入前做边界校验 */
    if (index >= 0 && index < heapovf_5y_SPAN) {
        heap[index] = 42;
    }

    free(heap);
    return 0;
}

int func_heapovf_5_y(void) {
    return heapovf_5y_advance_and_write();	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_6n_RING 14

/* 通过别名指针链填充堆环, 上界超出申请量 */
static int heapovf_6n_fill_ring(void) {
    int *ring = (int *)malloc(heapovf_6n_RING * sizeof(int));
    int *alias;
    int *cursor;
    int i;

    if (ring == NULL) {
        return -1;
    }
    alias = ring;
    cursor = alias;         /* 二级别名链: cursor -> alias -> ring */

    for (i = 0; i <= heapovf_6n_RING; i++) {   /* off-by-one: i 可达 RING */
        cursor[i] = i;  /* 不合规 */
    }

    printf("[RING] head=%d\n", ring[0]);
    free(ring);
    return 0;
}

int func_heapovf_6_n(void) {
    return heapovf_6n_fill_ring();
}

/*************************************************************************************
函数名：func_heapovf_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_6y_RING 14

/* 通过别名指针链填充堆环, 上界不超出申请量 */
static int heapovf_6y_fill_ring(void) {
    int *ring = (int *)malloc(heapovf_6y_RING * sizeof(int));
    int *alias;
    int *cursor;
    int i;

    if (ring == NULL) {
        return -1;
    }
    alias = ring;
    cursor = alias;         /* 二级别名链: cursor -> alias -> ring */

    for (i = 0; i < heapovf_6y_RING; i++) {    /* 修复: i 最大为 RING-1 */
        cursor[i] = i;
    }

    printf("[RING] head=%d\n", ring[0]);
    free(ring);
    return 0;
}

int func_heapovf_6_y(void) {
    return heapovf_6y_fill_ring();	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_7n_SLOT 20

typedef struct {
    char pool[heapovf_7n_SLOT];        /* 有效索引 0..SLOT-1 */
    int  used;
} heapovf_7n_Arena;

/* 分配 Arena 后以别名指针越界写成员数组 */
static heapovf_7n_Arena *heapovf_7n_make_arena(int key) {
    heapovf_7n_Arena *a = (heapovf_7n_Arena *)malloc(sizeof(heapovf_7n_Arena));
    char *base;
    int i;

    if (a == NULL) {
        return NULL;
    }
    base = a->pool;         /* 别名: 指向堆结构体成员数组 */

    for (i = 0; i < heapovf_7n_SLOT; i++) {
        base[i] = (char)(i & 0x7f);
    }

    /* 边界判断 key <= SLOT 允许 key 取到 SLOT, 通过别名越界写 */
    if (0 < key && key <= heapovf_7n_SLOT) {
        base[key] = '#';  /* 不合规 */
    }

    a->used = heapovf_7n_SLOT;
    return a;
}

int func_heapovf_7_n(void) {
    heapovf_7n_Arena *a = heapovf_7n_make_arena(heapovf_7n_SLOT);    /* key 恰好等于容量 */
    if (a == NULL) {
        return -1;
    }
    printf("[MAIN] used=%d\n", a->used);
    free(a);
    return 0;
}

/*************************************************************************************
函数名：func_heapovf_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_7y_SLOT 20

typedef struct {
    char pool[heapovf_7y_SLOT];        /* 有效索引 0..SLOT-1 */
    int  used;
} heapovf_7y_Arena;

/* 分配 Arena 后以别名指针写入成员数组合法位置 */
static heapovf_7y_Arena *heapovf_7y_make_arena(int key) {
    heapovf_7y_Arena *a = (heapovf_7y_Arena *)malloc(sizeof(heapovf_7y_Arena));
    char *base;
    int i;

    if (a == NULL) {
        return NULL;
    }
    base = a->pool;         /* 别名: 指向堆结构体成员数组 */

    for (i = 0; i < heapovf_7y_SLOT; i++) {
        base[i] = (char)(i & 0x7f);
    }

    /* 修复: key < SLOT 才能保证别名写入仍在成员数组内 */
    if (0 < key && key < heapovf_7y_SLOT) {
        base[key] = '#';
    }

    a->used = heapovf_7y_SLOT;
    return a;
}

int func_heapovf_7_y(void) {
    heapovf_7y_Arena *a = heapovf_7y_make_arena(heapovf_7y_SLOT - 1);    /* 合法下标 */
    if (a == NULL) {
        return -1;
    }
    printf("[MAIN] used=%d\n", a->used);
    free(a);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_8n_ROWS 5
#define heapovf_8n_COLS 6

/* 构建堆矩阵, 随后越界写一整行 */
static int heapovf_8n_build_heap_grid(void) {
    int (*grid)[heapovf_8n_COLS];
    int (*row)[heapovf_8n_COLS];       /* 行指针别名 */
    int r, c;

    grid = (int (*)[heapovf_8n_COLS])malloc(heapovf_8n_ROWS * heapovf_8n_COLS * sizeof(int));
    if (grid == NULL) {
        return -1;
    }
    row = grid;

    for (r = 0; r < heapovf_8n_ROWS; r++) {
        for (c = 0; c < heapovf_8n_COLS; c++) {
            row[r][c] = r * heapovf_8n_COLS + c;
        }
    }

    /* 行下标取到 ROWS, 整行落在申请范围之外 */
    for (c = 0; c < heapovf_8n_COLS; c++) {
        row[heapovf_8n_ROWS][c] = 0;  /* 不合规 */
    }

    printf("[GRID] head=%d\n", grid[0][0]);
    free(grid);
    return 0;
}

int func_heapovf_8_n(void) {
    return heapovf_8n_build_heap_grid();
}

/*************************************************************************************
函数名：func_heapovf_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_8y_ROWS 5
#define heapovf_8y_COLS 6

/* 构建堆矩阵, 随后写入最后一行 */
static int heapovf_8y_build_heap_grid(void) {
    int (*grid)[heapovf_8y_COLS];
    int (*row)[heapovf_8y_COLS];       /* 行指针别名 */
    int r, c;

    grid = (int (*)[heapovf_8y_COLS])malloc(heapovf_8y_ROWS * heapovf_8y_COLS * sizeof(int));
    if (grid == NULL) {
        return -1;
    }
    row = grid;

    for (r = 0; r < heapovf_8y_ROWS; r++) {
        for (c = 0; c < heapovf_8y_COLS; c++) {
            row[r][c] = r * heapovf_8y_COLS + c;
        }
    }

    /* 修复: 行下标 ROWS-1 为最后一个合法行 */
    for (c = 0; c < heapovf_8y_COLS; c++) {
        row[heapovf_8y_ROWS - 1][c] = 0;
    }

    printf("[GRID] head=%d\n", grid[0][0]);
    free(grid);
    return 0;
}

int func_heapovf_8_y(void) {
    return heapovf_8y_build_heap_grid();	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_9n_CAP 12

/* 用别名指针填充堆缓冲区, 随后按累加得到的越界下标写哨兵 */
static int heapovf_9n_scatter_heap(int extra) {
    char *cells = (char *)malloc(heapovf_9n_CAP);
    char *cur;              /* 别名: 指向堆缓冲区 */
    int pos = heapovf_9n_CAP - 1;      /* 合法起点 */
    int i;

    if (cells == NULL) {
        return -1;
    }
    cur = cells;

    for (i = 0; i < heapovf_9n_CAP; i++) {
        cur[i] = (char)(i + 1);
    }

    if (extra > 0) {
        pos += extra;       /* pos 累加后越过申请上界 */
    }

    cur[pos] = '!';  /* 不合规 */

    printf("[SCATTER] head=%d\n", cells[0]);
    free(cells);
    return pos;
}

int func_heapovf_9_n(void) {
    int n = heapovf_9n_scatter_heap(5);    /* extra=5, pos 变为 CAP+4 */
    printf("[MAIN] pos=%d\n", n);
    return 0;
}

/*************************************************************************************
函数名：func_heapovf_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_9y_CAP 12

/* 用别名指针填充堆缓冲区, 随后按校验后的下标写哨兵 */
static int heapovf_9y_scatter_heap(int extra) {
    char *cells = (char *)malloc(heapovf_9y_CAP);
    char *cur;              /* 别名: 指向堆缓冲区 */
    int pos = heapovf_9y_CAP - 1;      /* 合法起点 */
    int i;

    if (cells == NULL) {
        return -1;
    }
    cur = cells;

    for (i = 0; i < heapovf_9y_CAP; i++) {
        cur[i] = (char)(i + 1);
    }

    if (extra > 0) {
        pos += extra;       /* pos 累加后可能越过申请上界 */
    }

    /* 修复: 写入前校验下标在 [0, CAP-1] 内 */
    if (pos >= 0 && pos < heapovf_9y_CAP) {
        cur[pos] = '!';
    }

    printf("[SCATTER] head=%d\n", cells[0]);
    free(cells);
    return pos;
}

int func_heapovf_9_y(void) {
    int n = heapovf_9y_scatter_heap(5);    /* extra=5, pos 变为 CAP+4 */
    printf("[MAIN] pos=%d\n", n);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_10n_ROWS 7

typedef struct {
    long val;
    int  flag;
} heapovf_10n_Entry;

/* 申请堆结构体数组, 并以超出元素数的上界继续写入（malloc 与越界写同函数） */
static int heapovf_10n_purge_heap(int limit) {
    heapovf_10n_Entry *tbl = (heapovf_10n_Entry *)malloc(heapovf_10n_ROWS * sizeof(heapovf_10n_Entry));
    heapovf_10n_Entry *walk;            /* 别名指针 */
    int i;
    int hits = 0;

    if (tbl == NULL) {
        return -1;
    }
    walk = tbl;

    for (i = 0; i < heapovf_10n_ROWS; i++) {
        walk[i].val = i;
        walk[i].flag = 0;
    }

    /* limit 超出元素个数时, 通过别名继续写入越界元素 */
    for (i = heapovf_10n_ROWS; i < limit; i++) {
        walk[i].val = -1;  /* 不合规 */
        hits++;
    }

    printf("[PURGE] r0=%ld\n", tbl[0].val);
    free(tbl);
    return hits;
}

int func_heapovf_10_n(void) {
    int n = heapovf_10n_purge_heap(heapovf_10n_ROWS + 3);
    printf("[MAIN] hits=%d\n", n);
    return 0;
}

/*************************************************************************************
函数名：func_heapovf_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_10y_ROWS 7

typedef struct {
    long val;
    int  flag;
} heapovf_10y_Entry;

/* 申请堆结构体数组, 清洗上界收敛到元素个数（malloc 与写同函数） */
static int heapovf_10y_purge_heap(int limit) {
    heapovf_10y_Entry *tbl = (heapovf_10y_Entry *)malloc(heapovf_10y_ROWS * sizeof(heapovf_10y_Entry));
    heapovf_10y_Entry *walk;            /* 别名指针 */
    int i;
    int hits = 0;

    if (tbl == NULL) {
        return -1;
    }
    walk = tbl;

    for (i = 0; i < heapovf_10y_ROWS; i++) {
        walk[i].val = i;
        walk[i].flag = 0;
    }

    /* 修复: limit 超出元素个数时收敛到 ROWS, 循环体不执行 */
    if (limit > heapovf_10y_ROWS) {
        limit = heapovf_10y_ROWS;
    }

    for (i = heapovf_10y_ROWS; i < limit; i++) {
        walk[i].val = -1;
        hits++;
    }

    printf("[PURGE] r0=%ld\n", tbl[0].val);
    free(tbl);
    return hits;
}

int func_heapovf_10_y(void) {
    int n = heapovf_10y_purge_heap(heapovf_10y_ROWS + 3);
    printf("[MAIN] hits=%d\n", n);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_heapovf_11_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_11n_CAP 8

/* ---------- 第 5 跳: 指针别名 + 条件只读, 再跨文件进入 helper ---------- */
static int heapovf_11n_L5(int n)
{
    const int *alias = &n;                  /* 只读别名, 不修改 n */
    int probe = 0;

    if (*alias >= 0) {
        probe = *alias;                     /* 旁路读取, 不影响返回值 */
    }
    printf("[L5] probe=%d\n", probe);
    return heapovf_11n_helper_entry(n);                 /* 第 6 跳: 跨翻译单元 */
}

/* ---------- 第 4 跳: 局部数组 + 遍历累加 ---------- */
static int heapovf_11n_L4(int n)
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
    printf("[L4] seen=%d\n", seen);
    return heapovf_11n_L5(n);
}

/* ---------- 第 3 跳: switch 多分支 ---------- */
static int heapovf_11n_L3(int n)
{
    int mode = n % 3;                       /* 只读参与分支选择 */
    int step = 0;

    switch (mode) {
        case 0:  step = 1;  break;
        case 1:  step = 2;  break;
        default: step = 4;  break;
    }
    printf("[L3] mode=%d step=%d\n", mode, step);
    return heapovf_11n_L4(n);
}

/* ---------- 第 2 跳: 结构体打包上下文 ---------- */
struct heapovf_11n_ctx {
    int  id;
    int  level;
    char tag;
};

static int heapovf_11n_L2(int n)
{
    struct heapovf_11n_ctx c;

    c.id    = n;
    c.level = 2;
    c.tag   = 'H';
    printf("[L2] id=%d level=%d tag=%c\n", c.id, c.level, c.tag);
    return heapovf_11n_L3(n);
}

/* ---------- 第 1 跳: 循环 + 数组差分 ---------- */
static int heapovf_11n_L1(int n)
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
    printf("[L1] diff=%d\n", diff);
    return heapovf_11n_L2(n);                           /* n 原样下传 */
}

int func_heapovf_11_n(void) {
    int *heap = (int *)malloc(heapovf_11n_CAP * sizeof(int));   /* 8 个 int 的堆缓冲区 */
    int  i;
    int  idx;

    if (heap == NULL) {                     /* 判空, 避免 NPD */
        return -1;
    }

    /* 先填充堆数组, 保证缓冲区被真实使用 */
    for (i = 0; i < heapovf_11n_CAP; i++) {
        heap[i] = i;
    }

    /* 10 跳跨文件链把 CAP-1=7 放大成 CAP=8, 恰好越过上界一个元素 */
    idx = heapovf_11n_L1(heapovf_11n_CAP - 1);

    heap[idx] = 99;                         /* 不合规 */

    printf("[MAIN] head=%d idx=%d\n", heap[0], idx);
    free(heap);                             /* 及时释放, 避免泄漏 */
    return 0;
}

/*************************************************************************************
函数名：func_heapovf_11_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define heapovf_11y_CAP 8

/* ---------- 第 5 跳: 指针别名 + 条件只读, 再跨文件进入 helper ---------- */
static int heapovf_11y_L5(int n)
{
    const int *alias = &n;
    int probe = 0;

    if (*alias >= 0) {
        probe = *alias;
    }
    printf("[L5] probe=%d\n", probe);
    return heapovf_11y_helper_entry(n);                 /* 第 6 跳: 跨翻译单元 */
}

/* ---------- 第 4 跳: 局部数组 + 遍历累加 ---------- */
static int heapovf_11y_L4(int n)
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
    printf("[L4] seen=%d\n", seen);
    return heapovf_11y_L5(n);
}

/* ---------- 第 3 跳: switch 多分支 ---------- */
static int heapovf_11y_L3(int n)
{
    int mode = n % 3;
    int step = 0;

    switch (mode) {
        case 0:  step = 1;  break;
        case 1:  step = 2;  break;
        default: step = 4;  break;
    }
    printf("[L3] mode=%d step=%d\n", mode, step);
    return heapovf_11y_L4(n);
}

/* ---------- 第 2 跳: 结构体打包上下文 ---------- */
struct heapovf_11y_ctx {
    int  id;
    int  level;
    char tag;
};

static int heapovf_11y_L2(int n)
{
    struct heapovf_11y_ctx c;

    c.id    = n;
    c.level = 2;
    c.tag   = 'H';
    printf("[L2] id=%d level=%d tag=%c\n", c.id, c.level, c.tag);
    return heapovf_11y_L3(n);
}

/* ---------- 第 1 跳: 循环 + 数组差分 ---------- */
static int heapovf_11y_L1(int n)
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
    printf("[L1] diff=%d\n", diff);
    return heapovf_11y_L2(n);
}

int func_heapovf_11_y(void) {
    int *heap = (int *)malloc(heapovf_11y_CAP * sizeof(int));
    int  i;
    int  idx;

    if (heap == NULL) {
        return -1;
    }

    for (i = 0; i < heapovf_11y_CAP; i++) {
        heap[i] = i;
    }

    /* 10 跳跨文件链返回的下标已被链尾收敛到合法范围内 */
    idx = heapovf_11y_L1(heapovf_11y_CAP - 1);

    heap[idx] = 99;

    printf("[MAIN] head=%d idx=%d\n", heap[0], idx);
    free(heap);
    return 0;	/* 合规 */
}
