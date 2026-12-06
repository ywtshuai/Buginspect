/*************************************************************************************
文件名：ret_stack_addr_1.c
规则号：SAGA RET_STACK_ADDR_S
规则描述：返回栈变量的地址
级别：——
内容：RET_STACK_ADDR_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include "RET_STACK_ADDR_S-3-3.h"

/*************************************************************************************
函数名：func_retstack_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define retstack_1n_STR_MAX 16

/* 返回局部数组地址 */
static char *retstack_1n_get_name(void) {
    char name[retstack_1n_STR_MAX];                 /* 局部数组在栈上 */
    return name;  /* 不合规 */         /* RET_STACK_ADDR_S: 返回栈变量地址 */
}

int func_retstack_1_n(void) {
    char *p = retstack_1n_get_name();

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] name=%s\n", p);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_1y_STR_MAX 16

/* 修复: 由调用方提供缓冲区, 函数只负责填充 */
static char *retstack_1y_get_name(char *out, int cap) {
    if (out == NULL || cap < retstack_1y_STR_MAX) {
        return NULL;
    }
    out[0] = '\0';                      /* 填充调用方缓冲区 */
    return out;
}

int func_retstack_1_y(void) {
    char name[retstack_1y_STR_MAX];                 /* 调用方持有缓冲区(栈上, 生命周期足够) */
    char *p = retstack_1y_get_name(name, retstack_1y_STR_MAX);

    /* 访问调用方自身的有效内存 */
    printf("[MAIN] name=%s\n", p != NULL ? p : "(null)");

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 返回局部整数数组地址 */
static int *retstack_2n_get_samples(void) {
    int samples[8];                     /* 局部数组在栈上 */
    return samples;  /* 不合规 */      /* RET_STACK_ADDR_S: 返回栈变量地址 */
}

int func_retstack_2_n(void) {
    int *p = retstack_2n_get_samples();

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] samples[0]=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_2y_SAMPLE_N 8

/* 修复: 由调用方提供缓冲区并返回同一指针 */
static int *retstack_2y_get_samples(int *out, int n) {
    int i;

    if (out == NULL) {
        return NULL;
    }
    for (i = 0; i < n; i++) {
        out[i] = i;
    }
    return out;
}

int func_retstack_2_y(void) {
    int samples[retstack_2y_SAMPLE_N];              /* 调用方持有缓冲区 */
    int *p = retstack_2y_get_samples(samples, retstack_2y_SAMPLE_N);

    /* 访问调用方自身的有效内存 */
    printf("[MAIN] samples[0]=%d\n", p != NULL ? p[0] : -1);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define retstack_3n_ROWS 4
#define retstack_3n_COLS 8

/* 返回局部二维数组第 row 行的地址 */
static int *retstack_3n_get_row(int row) {
    int matrix[retstack_3n_ROWS][retstack_3n_COLS];             /* 局部二维数组在栈上 */
    return matrix[row];  /* 不合规 */  /* RET_STACK_ADDR_S: 返回栈数组行地址 */
}

int func_retstack_3_n(void) {
    int *p = retstack_3n_get_row(0);

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] row[0]=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_3y_ROWS 4
#define retstack_3y_COLS 8

/* 修复: 把第 row 行拷贝到调用方缓冲区, 返回调用方缓冲区 */
static int *retstack_3y_get_row(int row, int *out, int n) {
    int col;

    if (out == NULL || n < retstack_3y_COLS) {
        return NULL;
    }
    for (col = 0; col < retstack_3y_COLS; col++) {
        out[col] = row * retstack_3y_COLS + col;
    }
    return out;
}

int func_retstack_3_y(void) {
    int rowbuf[retstack_3y_COLS];                   /* 调用方持有行缓冲 */
    int *p = retstack_3y_get_row(0, rowbuf, retstack_3y_COLS);

    /* 访问调用方自身的有效内存 */
    printf("[MAIN] row[0]=%d\n", p != NULL ? p[0] : -1);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 最内层: 返回局部数组地址 */
static int *retstack_4n_inner_source(void) {
    int values[6];                      /* 局部数组在栈上 */
    return values;  /* 不合规 */       /* RET_STACK_ADDR_S: 返回栈变量地址 */
}

/* 中间层: 继续向上透传返回的地址 */
static int *retstack_4n_middle_relay(void) {
    return retstack_4n_inner_source();
}

int func_retstack_4_n(void) {
    int *p = retstack_4n_middle_relay();

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] values[0]=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_4y_SAMPLE_N 6

/* 最内层: 使用 static 数组, 其生命周期贯穿整个程序 */
static int *retstack_4y_inner_source(void) {
    static int values[retstack_4y_SAMPLE_N];        /* 修复: static 数组不在栈上 */
    int i;

    for (i = 0; i < retstack_4y_SAMPLE_N; i++) {
        values[i] = i * 2;
    }
    return values;                      /* 返回 static 数组地址, 安全 */
}

/* 中间层: 继续向上透传返回的地址 */
static int *retstack_4y_middle_relay(void) {
    return retstack_4y_inner_source();
}

int func_retstack_4_y(void) {
    int *p = retstack_4y_middle_relay();

    /* 访问仍然有效的 static 内存 */
    printf("[MAIN] values[0]=%d\n", p[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 依据 flag 返回不同局部数组地址 */
static int *retstack_5n_select_buffer(int flag) {
    int buf_a[8];                       /* 局部数组 A */
    int buf_b[8];                       /* 局部数组 B */

    if (flag) {
        return buf_a;  /* 不合规 */    /* RET_STACK_ADDR_S: 返回栈数组 A 地址 */
    }
    return buf_b;  /* 不合规 */        /* RET_STACK_ADDR_S: 返回栈数组 B 地址 */
}

int func_retstack_5_n(void) {
    int *p = retstack_5n_select_buffer(1);

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] buf[0]=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_5y_BUF_N 8

/* 依据 flag 返回不同数组地址: 修复后均为 static 数组 */
static int *retstack_5y_select_buffer(int flag) {
    static int buf_a[retstack_5y_BUF_N];            /* 修复: static 数组 A */
    static int buf_b[retstack_5y_BUF_N];            /* 修复: static 数组 B */
    int i;

    for (i = 0; i < retstack_5y_BUF_N; i++) {
        if (flag) {
            buf_a[i] = i;
        } else {
            buf_b[i] = i;
        }
    }

    if (flag) {
        return buf_a;                   /* 返回 static 数组地址, 安全 */
    }
    return buf_b;                       /* 返回 static 数组地址, 安全 */
}

int func_retstack_5_y(void) {
    int *p = retstack_5y_select_buffer(1);

    /* 访问仍然有效的 static 内存 */
    printf("[MAIN] buf[0]=%d\n", p[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define retstack_6n_N 6

/* 建立指向局部数组的别名指针并返回 */
static int *retstack_6n_alias_source(void) {
    int  buf[retstack_6n_N];                        /* 局部数组在栈上 */
    int *p = buf;                       /* 局部别名指针 */

    return p;  /* 不合规 */            /* RET_STACK_ADDR_S: 经别名返回栈数组地址 */
}

int func_retstack_6_n(void) {
    int *p = retstack_6n_alias_source();

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] buf0=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_6y_N 6

/* 建立指向 static 数组的别名指针并返回 */
static int *retstack_6y_alias_source(void) {
    static int  buf[retstack_6y_N];                 /* 修复: static 数组不在栈上 */
    int        *p = buf;                /* 别名指针指向 static 数组 */
    int         i;

    for (i = 0; i < retstack_6y_N; i++) {
        buf[i] = i + 1;
    }
    return p;                           /* 返回 static 数组地址, 安全 */
}

int func_retstack_6_y(void) {
    int *p = retstack_6y_alias_source();

    /* 访问仍然有效的 static 内存 */
    printf("[MAIN] buf0=%d\n", p[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define retstack_7n_N 8

typedef struct {
    int  slot[retstack_7n_N];                       /* 局部结构体成员数组 */
    int  n;
} retstack_7n_Holder;

/* 返回局部结构体成员数组地址 */
static int *retstack_7n_holder_source(void) {
    retstack_7n_Holder h;                           /* 局部结构体在栈上 */

    h.n = 0;

    return h.slot;  /* 不合规 */       /* RET_STACK_ADDR_S: 返回栈结构体成员数组地址 */
}

int func_retstack_7_n(void) {
    int *p = retstack_7n_holder_source();

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] slot0=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_7y_N 8

typedef struct {
    int  slot[retstack_7y_N];
    int  n;
} retstack_7y_Holder;

/* 返回 static 结构体成员数组地址 */
static int *retstack_7y_holder_source(void) {
    static retstack_7y_Holder h;                    /* 修复: static 结构体不在栈上 */
    int i;

    h.n = retstack_7y_N;
    for (i = 0; i < retstack_7y_N; i++) {
        h.slot[i] = i * 3;
    }

    return h.slot;                      /* 返回 static 成员数组地址, 安全 */
}

int func_retstack_7_y(void) {
    int *p = retstack_7y_holder_source();

    /* 访问仍然有效的 static 内存 */
    printf("[MAIN] slot0=%d\n", p[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define retstack_8n_ROWS 4
#define retstack_8n_COLS 6

/* 计算目标行下标后返回该行地址 */
static int *retstack_8n_row_source(int target) {
    int matrix[retstack_8n_ROWS][retstack_8n_COLS];             /* 局部二维数组在栈上 */
    int r;
    int c;
    int pick = 0;

    /* 嵌套循环扫描并选出最终行下标 */
    for (r = 0; r < retstack_8n_ROWS; r++) {
        for (c = 0; c < retstack_8n_COLS; c++) {
            if (r == target) {
                pick = r;
            }
        }
    }

    return matrix[pick];  /* 不合规 */ /* RET_STACK_ADDR_S: 返回栈二维数组行地址 */
}

int func_retstack_8_n(void) {
    int *p = retstack_8n_row_source(2);

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] row0=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_8y_ROWS 4
#define retstack_8y_COLS 6

/* 计算目标行下标后返回该行地址 */
static int *retstack_8y_row_source(int target) {
    static int matrix[retstack_8y_ROWS][retstack_8y_COLS];      /* 修复: static 二维数组不在栈上 */
    int r;
    int c;
    int pick = 0;

    /* 嵌套循环扫描并选出最终行下标 */
    for (r = 0; r < retstack_8y_ROWS; r++) {
        for (c = 0; c < retstack_8y_COLS; c++) {
            matrix[r][c] = r * retstack_8y_COLS + c;
            if (r == target) {
                pick = r;
            }
        }
    }

    return matrix[pick];                /* 返回 static 行地址, 安全 */
}

int func_retstack_8_y(void) {
    int *p = retstack_8y_row_source(2);

    /* 访问仍然有效的 static 内存 */
    printf("[MAIN] row0=%d\n", p[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define retstack_9n_N 5

/* 最内层: 建立别名指针并返回局部数组地址 */
static int *retstack_9n_deepest(void) {
    int  local[retstack_9n_N];                      /* 局部数组在栈上 */
    int *alias = local;                 /* 局部别名指针 */

    return alias;  /* 不合规 */        /* RET_STACK_ADDR_S: 经别名返回栈数组地址 */
}

/* 中间层: 原样转发返回的地址 */
static int *retstack_9n_relay_mid(void) {
    return retstack_9n_deepest();
}

/* 最外层: 继续向上透传 */
static int *retstack_9n_relay_top(void) {
    return retstack_9n_relay_mid();
}

int func_retstack_9_n(void) {
    int *p = retstack_9n_relay_top();

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] local0=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_9y_N 5

/* 最内层: 建立别名指针并返回 static 数组地址 */
static int *retstack_9y_deepest(void) {
    static int  local[retstack_9y_N];               /* 修复: static 数组不在栈上 */
    int        *alias = local;          /* 别名指针指向 static 数组 */
    int         i;

    for (i = 0; i < retstack_9y_N; i++) {
        local[i] = i * 5;
    }

    return alias;                       /* 返回 static 数组地址, 安全 */
}

/* 中间层: 原样转发返回的地址 */
static int *retstack_9y_relay_mid(void) {
    return retstack_9y_deepest();
}

/* 最外层: 继续向上透传 */
static int *retstack_9y_relay_top(void) {
    return retstack_9y_relay_mid();
}

int func_retstack_9_y(void) {
    int *p = retstack_9y_relay_top();

    /* 访问仍然有效的 static 内存 */
    printf("[MAIN] local0=%d\n", p[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define retstack_10n_N 6

/* 依据 mode 选择返回不同局部数组地址 */
static int *retstack_10n_pick_buffer(int mode) {
    int fast[retstack_10n_N];                        /* 局部数组 A */
    int safe[retstack_10n_N];                        /* 局部数组 B */
    int slow[retstack_10n_N];                        /* 局部数组 C */

    if (mode == 1) {
        return fast;  /* 不合规 */     /* RET_STACK_ADDR_S: 返回栈数组 A 地址 */
    } else {
        if (mode == 2) {
            return safe;  /* 不合规 */ /* RET_STACK_ADDR_S: 返回栈数组 B 地址 */
        }
    }
    return slow;  /* 不合规 */         /* RET_STACK_ADDR_S: 返回栈数组 C 地址 */
}

int func_retstack_10_n(void) {
    int *p = retstack_10n_pick_buffer(2);

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] buf0=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define retstack_10y_N 6

/* 依据 mode 选择返回不同数组地址: 修复后均为 static 数组 */
static int *retstack_10y_pick_buffer(int mode) {
    static int fast[retstack_10y_N];                 /* 修复: static 数组 A */
    static int safe[retstack_10y_N];                 /* 修复: static 数组 B */
    static int slow[retstack_10y_N];                 /* 修复: static 数组 C */
    int i;

    for (i = 0; i < retstack_10y_N; i++) {
        fast[i] = i;
        safe[i] = i + 100;
        slow[i] = i + 200;
    }

    if (mode == 1) {
        return fast;                    /* 返回 static 数组地址, 安全 */
    } else {
        if (mode == 2) {
            return safe;                /* 返回 static 数组地址, 安全 */
        }
    }
    return slow;                        /* 返回 static 数组地址, 安全 */
}

int func_retstack_10_y(void) {
    int *p = retstack_10y_pick_buffer(2);

    /* 访问仍然有效的 static 内存 */
    printf("[MAIN] buf0=%d\n", p[0]);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_retstack_11_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* ---------- L5：第 5 跳（被 L4 调用，转调跨文件 helper_entry） ---------- */
static int *retstack_11n_L5(void) {
    int tab[4];
    int i;
    int sum = 0;
    for (i = 0; i < 4; i++) {
        tab[i] = i * i;
        sum += tab[i];               /* 数组参与运算，有真实效果 */
    }
    printf("[L5] sum=%d\n", sum);
    return retstack_11n_helper_entry();           /* 第 6 跳：跨文件进入 helper */
}

/* ---------- L4：第 4 跳（指针别名 + 条件分支） ---------- */
static int *retstack_11n_L4(void) {
    int n = 3;
    int *alias = &n;                 /* 指针别名 */
    if (*alias > 0) {
        printf("[L4] n=%d\n", *alias);
    }
    return retstack_11n_L5();
}

/* ---------- L3：第 3 跳（局部数组循环填充） ---------- */
static int *retstack_11n_L3(void) {
    int buf[3];
    int i;
    for (i = 0; i < 3; i++) {
        buf[i] = i + 1;
    }
    printf("[L3] buf[2]=%d\n", buf[2]);
    return retstack_11n_L4();
}

/* ---------- L2：第 2 跳（循环 + 条件计数） ---------- */
static int *retstack_11n_L2(void) {
    int flag = 0;
    int i;
    for (i = 0; i < 5; i++) {
        if (i % 2 == 0) {
            flag++;
        }
    }
    printf("[L2] flag=%d\n", flag);
    return retstack_11n_L3();
}

/* ---------- L1：第 1 跳（main 直接调用，指针别名读取） ---------- */
static int *retstack_11n_L1(void) {
    int seed = 7;
    int *pp = &seed;                 /* 指针别名 */
    printf("[L1] seed=%d\n", *pp);
    return retstack_11n_L2();
}

int func_retstack_11_n(void) {
    int data[6];
    int i;
    for (i = 0; i < 6; i++) {
        data[i] = i * 2;             /* main 内实质逻辑，数组被读用 */
    }
    printf("[MAIN] data[5]=%d\n", data[5]);

    int *p = retstack_11n_L1();                   /* 经 10 跳跨文件链取回栈数组地址 */

    /* 调用方访问已失效的栈内存 */
    printf("[MAIN] p[0]=%d\n", p[0]);

    return 0;
}

/*************************************************************************************
函数名：func_retstack_11_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* ---------- L5：第 5 跳 ---------- */
static int *retstack_11y_L5(int *out) {
    int tab[4];
    int i;
    int sum = 0;
    for (i = 0; i < 4; i++) {
        tab[i] = i * i;
        sum += tab[i];
    }
    printf("[L5] sum=%d\n", sum);
    return retstack_11y_helper_entry(out);        /* 第 6 跳：跨文件进入 helper */
}

/* ---------- L4：第 4 跳（指针别名 + 条件分支） ---------- */
static int *retstack_11y_L4(int *out) {
    int n = 3;
    int *alias = &n;                 /* 指针别名 */
    if (*alias > 0) {
        printf("[L4] n=%d\n", *alias);
    }
    return retstack_11y_L5(out);
}

/* ---------- L3：第 3 跳（局部数组循环填充） ---------- */
static int *retstack_11y_L3(int *out) {
    int buf[3];
    int i;
    for (i = 0; i < 3; i++) {
        buf[i] = i + 1;
    }
    printf("[L3] buf[2]=%d\n", buf[2]);
    return retstack_11y_L4(out);
}

/* ---------- L2：第 2 跳（循环 + 条件计数） ---------- */
static int *retstack_11y_L2(int *out) {
    int flag = 0;
    int i;
    for (i = 0; i < 5; i++) {
        if (i % 2 == 0) {
            flag++;
        }
    }
    printf("[L2] flag=%d\n", flag);
    return retstack_11y_L3(out);
}

/* ---------- L1：第 1 跳（main 直接调用，指针别名读取） ---------- */
static int *retstack_11y_L1(int *out) {
    int seed = 7;
    int *pp = &seed;                 /* 指针别名 */
    printf("[L1] seed=%d\n", *pp);
    return retstack_11y_L2(out);
}

int func_retstack_11_y(void) {
    int data[6];                     /* 调用方持有缓冲区，生命周期覆盖使用点 */
    int i;
    for (i = 0; i < 6; i++) {
        data[i] = i * 2;
    }
    printf("[MAIN] data[5]=%d\n", data[5]);

    int *p = retstack_11y_L1(data);               /* 经 10 跳链取回调用方自身缓冲区地址 */

    if (p != NULL) {
        printf("[MAIN] p[0]=%d\n", p[0]);   /* 访问调用方自身的有效内存 */
    }

    return 0;	/* 合规 */
}
