/*************************************************************************************
文件名：divide_by_zero_1.c
规则号：SAGA DIVIDE_BY_ZERO_S
规则描述：除零错误
级别：——
内容：DIVIDE_BY_ZERO_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "DIVIDE_BY_ZERO_S-3-3.h"

/*************************************************************************************
函数名：func_divzero_1_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
int func_divzero_1_n(void) {
    int dividend = 100;
    int zero = 1 - 1;                   /* 常量表达式结果为 0 */

    /* 除数由常量表达式求得 0 */
    int result = dividend / zero;  /* 不合规 */  /* DIVIDE_BY_ZERO_S: 常量除数为0 */

    printf("[MAIN] result=%d\n", result);

    return 0;
}

/*************************************************************************************
函数名：func_divzero_1_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
int func_divzero_1_y(void) {
    int dividend = 100;
    int zero = 1 - 1;                   /* 常量表达式结果为 0 */

    /* 修复: 除数非 0 才执行除法 */
    int result = (zero != 0) ? (dividend / zero) : 0;

    printf("[MAIN] result=%d\n", result);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_2_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
int func_divzero_2_n(void) {
    int total = 500;
    int divisor = 0;                    /* 变量除数为 0 */

    /* 除数来自变量且恒为 0 */
    int avg = total / divisor;  /* 不合规 */  /* DIVIDE_BY_ZERO_S: 变量除数恒为0 */

    printf("[MAIN] avg=%d\n", avg);

    return 0;
}

/*************************************************************************************
函数名：func_divzero_2_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
int func_divzero_2_y(void) {
    int total = 500;
    int divisor = 0;                    /* 变量除数为 0 */
    int avg;

    /* 修复: 除法前判除数非 0 */
    if (divisor != 0) {
        avg = total / divisor;
    } else {
        avg = 0;                        /* 安全兜底 */
    }

    printf("[MAIN] avg=%d\n", avg);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_3_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 依据条件返回 0 或非零 */
static int divzero_3n_get_divisor(int mode) {
    if (mode == 0) {
        return 0;                       /* 返回 0 */
    }
    return 8;
}

int func_divzero_3_n(void) {
    int base = 256;

    /* 除数为函数返回值, mode==0 时返回 0 */
    int quotient = base / divzero_3n_get_divisor(0);  /* 不合规 */  /* DIVIDE_BY_ZERO_S: 返回值为0 */

    printf("[MAIN] quotient=%d\n", quotient);

    return 0;
}

/*************************************************************************************
函数名：func_divzero_3_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 依据条件返回非 0 除数 */
static int divzero_3y_get_divisor(int mode) {
    if (mode == 0) {
        return 1;                       /* 修复: 不返回 0, 兜底为 1 */
    }
    return 8;
}

int func_divzero_3_y(void) {
    int base = 256;

    /* 除数为函数返回值, 现恒非 0 */
    int quotient = base / divzero_3y_get_divisor(0);

    printf("[MAIN] quotient=%d\n", quotient);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_4_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
int func_divzero_4_n(void) {
    int value = 37;
    int mod_base = 0;

    /* 取模运算除数为 0 */
    int remainder = value % mod_base;  /* 不合规 */  /* DIVIDE_BY_ZERO_S: 取模除数为0 */

    printf("[MAIN] remainder=%d\n", remainder);

    return 0;
}

/*************************************************************************************
函数名：func_divzero_4_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
int func_divzero_4_y(void) {
    int value = 37;
    int mod_base = 0;
    int remainder;

    /* 修复: 取模前判除数非 0 */
    if (mod_base != 0) {
        remainder = value % mod_base;
    } else {
        remainder = 0;                  /* 安全兜底 */
    }

    printf("[MAIN] remainder=%d\n", remainder);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_5_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 计算平均值: 除数 divisor 来自参数 */
static int divzero_5n_average(int total, int divisor) {
    return total / divisor;  /* 不合规 */  /* DIVIDE_BY_ZERO_S: 参数除数为0 */
}

int func_divzero_5_n(void) {
    int sum = 480;
    int count = 0;                      /* 实参为 0, 跨函数传入 */

    int avg = divzero_5n_average(sum, count);

    printf("[MAIN] avg=%d\n", avg);

    return 0;
}

/*************************************************************************************
函数名：func_divzero_5_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 计算平均值: 除数 divisor 来自参数 */
static int divzero_5y_average(int total, int divisor) {
    /* 修复: 除法前判参数除数非 0 */
    if (divisor == 0) {
        return 0;                       /* 安全兜底 */
    }
    return total / divisor;
}

int func_divzero_5_y(void) {
    int sum = 480;
    int count = 0;                      /* 实参为 0, 跨函数传入 */

    int avg = divzero_5y_average(sum, count);

    printf("[MAIN] avg=%d\n", avg);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_6_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int base;
    int pad;
} divzero_6n_Ratio;

int func_divzero_6_n(void) {
    divzero_6n_Ratio ratio = { 720, 0 };
    divzero_6n_Ratio *ref = &ratio;
    divzero_6n_Ratio *alias = ref;             /* 多级别名链 */
    int divisor = 0;                /* 除数为 0 */
    int value = 12;

    /* 被除数来自结构体别名, 除数为恒 0 变量 */
    value = alias->base / divisor;  /* 不合规 */

    printf("[MAIN] value=%d pad=%d\n", value, alias->pad);
    return 0;
}

/*************************************************************************************
函数名：func_divzero_6_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
typedef struct {
    int base;
    int pad;
} divzero_6y_Ratio;

int func_divzero_6_y(void) {
    divzero_6y_Ratio ratio = { 720, 0 };
    divzero_6y_Ratio *ref = &ratio;
    divzero_6y_Ratio *alias = ref;             /* 多级别名链 */
    int divisor = 0;                /* 除数为 0 */
    int value = 12;

    /* 修复: 除数非 0 才执行除法, 否则保留原值 */
    if (divisor != 0) {
        value = alias->base / divisor;
    }

    printf("[MAIN] value=%d pad=%d\n", value, alias->pad);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_7_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define divzero_7n_ROUNDS 4

/* 累加各轮余数, 除数可能被分支清零 */
static int divzero_7n_accumulate(int limit) {
    int mod_base = 8;               /* 初值非零 */
    int total = 0;
    int i;

    for (i = 0; i < divzero_7n_ROUNDS; i++) {
        if (i == limit) {
            mod_base = 0;           /* 分支将除数清零 */
        }
        total += 100 % mod_base;  /* 不合规 */
    }
    return total;
}

int func_divzero_7_n(void) {
    /* limit=2, 第 3 轮 mod_base 变为 0 */
    printf("[MAIN] total=%d\n", divzero_7n_accumulate(2));
    return 0;
}

/*************************************************************************************
函数名：func_divzero_7_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define divzero_7y_ROUNDS 4

/* 累加各轮余数, 除数可能被分支清零 */
static int divzero_7y_accumulate(int limit) {
    int mod_base = 8;               /* 初值非零 */
    int total = 0;
    int i;

    for (i = 0; i < divzero_7y_ROUNDS; i++) {
        if (i == limit) {
            mod_base = 0;           /* 分支将除数清零 */
        }
        /* 修复: 每轮取模前校验除数非 0 */
        if (mod_base != 0) {
            total += 100 % mod_base;
        }
    }
    return total;
}

int func_divzero_7_y(void) {
    /* limit=2, 第 3 轮 mod_base 变为 0 */
    printf("[MAIN] total=%d\n", divzero_7y_accumulate(2));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_8_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define divzero_8n_ROUNDS 3

/* 依据模式选择除数, 再逐轮求商 */
static int divzero_8n_rescale(int input, int mode) {
    int divisor;
    int scale[divzero_8n_ROUNDS] = { 2, 5, 10 };
    int result = input;
    int i;

    if (mode == 0) {
        divisor = 0;                /* 分支将除数置 0 */
    } else {
        divisor = 8;
    }

    for (i = 0; i < divzero_8n_ROUNDS; i++) {
        result = result / divisor + scale[i];  /* 不合规 */
    }
    return result;
}

int func_divzero_8_n(void) {
    /* mode=0 时 divisor 为 0 */
    printf("[MAIN] result=%d\n", divzero_8n_rescale(4000, 0));
    return 0;
}

/*************************************************************************************
函数名：func_divzero_8_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define divzero_8y_ROUNDS 3

/* 依据模式选择除数, 再逐轮求商 */
static int divzero_8y_rescale(int input, int mode) {
    int divisor;
    int scale[divzero_8y_ROUNDS] = { 2, 5, 10 };
    int result = input;
    int i;

    if (mode == 0) {
        divisor = 0;                /* 分支将除数置 0 */
    } else {
        divisor = 8;
    }

    /* 修复: 进入循环前保证除数非 0 */
    if (divisor == 0) {
        divisor = 1;
    }

    for (i = 0; i < divzero_8y_ROUNDS; i++) {
        result = result / divisor + scale[i];
    }
    return result;
}

int func_divzero_8_y(void) {
    /* mode=0 时 divisor 原为 0, 现回退为 1 */
    printf("[MAIN] result=%d\n", divzero_8y_rescale(4000, 0));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_9_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
/* 最内层: 执行除法, rate 溯源为 0 */
static int divzero_9n_apply_rate(int amount, int rate) {
    int fee = amount / rate;  /* 不合规 */
    return fee + 1;
}

/* 中间层: 透传 rate 给最内层 */
static int divzero_9n_settle(int amount, int rate) {
    int extra = amount % 7;
    return divzero_9n_apply_rate(amount + extra, rate);
}

int func_divzero_9_n(void) {
    int amount = 960;
    int rate = 0;                   /* 0 值沿两级调用链下传 */

    printf("[MAIN] fee=%d\n", divzero_9n_settle(amount, rate));
    return 0;
}

/*************************************************************************************
函数名：func_divzero_9_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
/* 最内层: 执行除法, rate 经校验非 0 */
static int divzero_9y_apply_rate(int amount, int rate) {
    /* 修复: 除法前判除数非 0 */
    if (rate == 0) {
        return 1;                       /* 安全兜底 */
    }
    int fee = amount / rate;
    return fee + 1;
}

/* 中间层: 透传 rate 给最内层 */
static int divzero_9y_settle(int amount, int rate) {
    int extra = amount % 7;
    return divzero_9y_apply_rate(amount + extra, rate);
}

int func_divzero_9_y(void) {
    int amount = 960;
    int rate = 0;                   /* 0 值沿两级调用链下传 */

    printf("[MAIN] fee=%d\n", divzero_9y_settle(amount, rate));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_10_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define divzero_10n_LANES 4

/* 逐车道分摊总量, 分母由常量表达式求得 0 */
static int divzero_10n_per_lane(int total) {
    int zero = divzero_10n_LANES - divzero_10n_LANES;       /* 常量表达式结果为 0 */
    int capacity = 0;
    char used[divzero_10n_LANES] = {0};
    int lane;

    for (lane = 0; lane < divzero_10n_LANES; lane++) {
        used[lane] = (char)(lane + 1);
        capacity += total % zero;  /* 不合规 */
    }
    printf("[LANE] used0=%d\n", used[0]);
    return capacity;
}

int func_divzero_10_n(void) {
    printf("[MAIN] cap=%d\n", divzero_10n_per_lane(1024));
    return 0;
}

/*************************************************************************************
函数名：func_divzero_10_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define divzero_10y_LANES 4

/* 逐车道分摊总量, 分母经校验非 0 才参与取模 */
static int divzero_10y_per_lane(int total) {
    int zero = divzero_10y_LANES - divzero_10y_LANES;       /* 常量表达式结果为 0 */
    int capacity = 0;
    char used[divzero_10y_LANES] = {0};
    int lane;

    for (lane = 0; lane < divzero_10y_LANES; lane++) {
        used[lane] = (char)(lane + 1);
        /* 修复: 取模前校验除数非 0 */
        if (zero != 0) {
            capacity += total % zero;
        }
    }
    printf("[LANE] used0=%d\n", used[0]);
    return capacity;
}

int func_divzero_10_y(void) {
    printf("[MAIN] cap=%d\n", divzero_10y_per_lane(1024));
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_11_n
合规性：不合规
用例描述：case_007: 必定/条件触发除零 - main.c 内 wrapper 函数
**************************************************************************************/
/* Step4: 额外混淆函数 - 哈希种子 */
static int divzero_11n_hash_seed(int val) {
    return (val * 2654435761U) & 0xFF;
}

/* main.c 内 wrapper: 封装跨文件调用 */
static int divzero_11n_W_fetch(void) {
    return divzero_11n_get_divisor();  /* 调用helper, 返回0 */
}

int func_divzero_11_n(void) {
    static volatile int divzero_11n_argc_seed;
    int argc = divzero_11n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    int numerator = 7000;

    if (argc < 2) {
        printf("[case_007] 用法: %s <整数 0-9>\n", argv[0]);
        printf("  0-4: 必定触发, 5-9: 条件触发\n");
        return 1;
    }

    int test_id = atoi(argv[1]);
    printf("[case_007] 除零测试(main内wrapper函数, 跨文件)\n");
    printf("  测试场景: %d\n", test_id);

    /* Step4: 调用混淆哈希函数 */
    int hash = divzero_11n_hash_seed(test_id);
    printf("  混淆哈希hash = %d\n", hash);

    int divisor;

    /* ==== Step3: switch+goto混合混淆 ==== */
    {
        int rot = test_id;
        switch (rot % 3) {
            case 0: goto rot_case0;
            case 1: goto rot_case1;
            case 2: goto rot_case2;
        }
    rot_case0: rot += 10; goto rot_done;
    rot_case1: rot += 20; goto rot_done;
    rot_case2: rot += 30; goto rot_done;
    rot_done:
        printf("  混淆旋转值rot = %d\n", rot);
    }
    /* ==== 混淆结束 ==== */

    if (test_id <= 4) {
        /* 必定触发: 通过W_fetch间接获取除数0 */
        divisor = divzero_11n_W_fetch();  /* 间接调用, 返回0 */
    } else {
        /* 条件触发: wrapper + 内层条件 */
        if (test_id == 5 && test_id >= 5) {       /* 真 -> 触发 */
            divisor = divzero_11n_W_fetch();
        } else if (test_id == 6 && test_id != 0) { /* 真 -> 触发 */
            divisor = divzero_11n_W_fetch();
        } else if (test_id == 7 && test_id < 10) { /* 真 -> 触发 */
            divisor = divzero_11n_W_fetch();
        } else if (test_id == 8 && test_id + 1 == 9) { /* 真 -> 触发 */
            divisor = divzero_11n_W_fetch();
        } else if (test_id == 9 && test_id * 1 == 9) { /* 真 -> 触发 */
            divisor = divzero_11n_W_fetch();
        } else {
            divisor = 7;  /* 安全默认 */
        }
    }

    printf("  被除数 = %d, 除数 = %d\n", numerator, divisor);

    /* ==== SINK: 除法运算 ==== */
    /* 当 divisor=0 时触发 DIVIDE_BY_ZERO_S */
    int result = numerator / divisor;  /* 不合规 */
    /* ==== END SINK ==== */
    printf("  结果 = %d\n", result);

    return 0;
}

/*************************************************************************************
函数名：func_divzero_11_y
合规性：合规
用例描述：case_011 合规样例: 必定/条件触发除零 - main.c 内 wrapper 函数
**************************************************************************************/
/* Step4: 额外混淆函数 - 哈希种子 */
static int divzero_11y_hash_seed(int val) {
    return (val * 2654435761U) & 0xFF;
}

/* main.c 内 wrapper: 封装跨文件调用 */
static int divzero_11y_W_fetch(void) {
    return divzero_11y_get_divisor();  /* 调用helper, 返回0 */
}

int func_divzero_11_y(void) {
    static volatile int divzero_11y_argc_seed;
    int argc = divzero_11y_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    int numerator = 7000;

    if (argc < 2) {
        printf("[case_007] 用法: %s <整数 0-9>\n", argv[0]);
        printf("  0-4: 必定触发, 5-9: 条件触发\n");
        return 1;
    }

    int test_id = atoi(argv[1]);
    printf("[case_007] 除零测试(main内wrapper函数, 跨文件)\n");
    printf("  测试场景: %d\n", test_id);

    /* Step4: 调用混淆哈希函数 */
    int hash = divzero_11y_hash_seed(test_id);
    printf("  混淆哈希hash = %d\n", hash);

    int divisor;

    /* ==== Step3: switch+goto混合混淆 ==== */
    {
        int rot = test_id;
        switch (rot % 3) {
            case 0: goto rot_case0;
            case 1: goto rot_case1;
            case 2: goto rot_case2;
        }
    rot_case0: rot += 10; goto rot_done;
    rot_case1: rot += 20; goto rot_done;
    rot_case2: rot += 30; goto rot_done;
    rot_done:
        printf("  混淆旋转值rot = %d\n", rot);
    }
    /* ==== 混淆结束 ==== */

    if (test_id <= 4) {
        /* 必定触发: 通过W_fetch间接获取除数0 */
        divisor = divzero_11y_W_fetch();  /* 间接调用, 返回0 */
    } else {
        /* 条件触发: wrapper + 内层条件 */
        if (test_id == 5 && test_id >= 5) {       /* 真 -> 触发 */
            divisor = divzero_11y_W_fetch();
        } else if (test_id == 6 && test_id != 0) { /* 真 -> 触发 */
            divisor = divzero_11y_W_fetch();
        } else if (test_id == 7 && test_id < 10) { /* 真 -> 触发 */
            divisor = divzero_11y_W_fetch();
        } else if (test_id == 8 && test_id + 1 == 9) { /* 真 -> 触发 */
            divisor = divzero_11y_W_fetch();
        } else if (test_id == 9 && test_id * 1 == 9) { /* 真 -> 触发 */
            divisor = divzero_11y_W_fetch();
        } else {
            divisor = 7;  /* 安全默认 */
        }
    }

    printf("  被除数 = %d, 除数 = %d\n", numerator, divisor);

    /* ==== SINK: 除法运算 ==== */
    /* 当 divisor=0 时触发 DIVIDE_BY_ZERO_S */
    int result = numerator / divisor;
    /* ==== END SINK ==== */
    printf("  结果 = %d\n", result);

    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_12_n
合规性：不合规
用例描述：============================================================
**************************************************************************************/
#define divzero_12n_NUM   120
#define divzero_12n_SCALE 40

/* ---------- 第 5 跳: 循环 + 数组差分, 再跨文件进入 helper ---------- */
static int divzero_12n_L5(int n)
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
    return divzero_12n_helper_entry(n);                 /* 第 6 跳: 跨翻译单元 */
}

/* ---------- 第 4 跳: 指针别名 + 条件只读 ---------- */
static int divzero_12n_L4(int n)
{
    const int *alias = &n;                  /* 只读别名, 不修改 n */
    int probe = 0;

    if (*alias >= 0) {
        probe = *alias;
    }
    printf("[L4] probe=%d\n", probe);
    return divzero_12n_L5(n);
}

/* ---------- 第 3 跳: 局部数组 + 遍历求和 ---------- */
static int divzero_12n_L3(int n)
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
    return divzero_12n_L4(n);
}

/* ---------- 第 2 跳: switch 多分支 ---------- */
static int divzero_12n_L2(int n)
{
    int mode = n % 3;
    int step = 0;

    switch (mode) {
        case 0:  step = 1;  break;
        case 1:  step = 2;  break;
        default: step = 4;  break;
    }
    printf("[L2] mode=%d step=%d\n", mode, step);
    return divzero_12n_L3(n);
}

/* ---------- 第 1 跳: 结构体打包上下文 ---------- */
struct divzero_12n_ctx {
    int  id;
    int  level;
    char tag;
};

static int divzero_12n_L1(int n)
{
    struct divzero_12n_ctx c;

    c.id    = n;
    c.level = 1;
    c.tag   = 'D';
    printf("[L1] id=%d level=%d tag=%c\n", c.id, c.level, c.tag);
    return divzero_12n_L2(n);                           /* n 原样下传, 不走旁路 */
}

int func_divzero_12_n(void) {
    int numerator = divzero_12n_NUM;
    int divisor;
    int result;

    /* 10 跳跨文件链把 SCALE 变成 0, 作为除数 */
    divisor = divzero_12n_L1(divzero_12n_SCALE);

    result = numerator / divisor;           /* 不合规 */

    printf("[MAIN] result=%d\n", result);
    return 0;
}

/*************************************************************************************
函数名：func_divzero_12_y
合规性：合规
用例描述：============================================================
**************************************************************************************/
#define divzero_12y_NUM   120
#define divzero_12y_SCALE 40

/* ---------- 第 5 跳: 循环 + 数组差分, 再跨文件进入 helper ---------- */
static int divzero_12y_L5(int n)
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
    return divzero_12y_helper_entry(n);                 /* 第 6 跳: 跨翻译单元 */
}

/* ---------- 第 4 跳: 指针别名 + 条件只读 ---------- */
static int divzero_12y_L4(int n)
{
    const int *alias = &n;
    int probe = 0;

    if (*alias >= 0) {
        probe = *alias;
    }
    printf("[L4] probe=%d\n", probe);
    return divzero_12y_L5(n);
}

/* ---------- 第 3 跳: 局部数组 + 遍历求和 ---------- */
static int divzero_12y_L3(int n)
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
    return divzero_12y_L4(n);
}

/* ---------- 第 2 跳: switch 多分支 ---------- */
static int divzero_12y_L2(int n)
{
    int mode = n % 3;
    int step = 0;

    switch (mode) {
        case 0:  step = 1;  break;
        case 1:  step = 2;  break;
        default: step = 4;  break;
    }
    printf("[L2] mode=%d step=%d\n", mode, step);
    return divzero_12y_L3(n);
}

/* ---------- 第 1 跳: 结构体打包上下文 ---------- */
struct divzero_12y_ctx {
    int  id;
    int  level;
    char tag;
};

static int divzero_12y_L1(int n)
{
    struct divzero_12y_ctx c;

    c.id    = n;
    c.level = 1;
    c.tag   = 'D';
    printf("[L1] id=%d level=%d tag=%c\n", c.id, c.level, c.tag);
    return divzero_12y_L2(n);
}

int func_divzero_12_y(void) {
    int numerator = divzero_12y_NUM;
    int divisor;
    int result;

    /* 10 跳跨文件链返回非 0 的 41, 作为除数 */
    divisor = divzero_12y_L1(divzero_12y_SCALE);

    result = numerator / divisor;

    printf("[MAIN] result=%d\n", result);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_13_n
合规性：不合规
用例描述：lib.c hands back a value derived from rand(); main.c reaches it
**************************************************************************************/
extern int divzero_13n_getdiv(void);

int func_divzero_13_n(void) {
    int a = divzero_13n_getdiv();
    int *p = &a;     /* first alias */
    int *q = p;      /* second alias: q -> a */
    return 100 / (*q);  /* 不合规 */
}

/*************************************************************************************
函数名：func_divzero_13_y
合规性：合规
用例描述：Looks like a divide-by-zero sink, but the only path that would make the
**************************************************************************************/
int func_divzero_13_y(void) {
    int divisor = 5;
    int *p = &divisor;
    int *q = p;            /* alias points at a provably nonzero object */

    if (divisor == 0) {    /* unreachable: divisor is folded to 5 */
        return 1000 / (*q);
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_14_n
合规性：不合规
用例描述：The divisor lives in main.c but is only reachable through an alias
**************************************************************************************/
extern int divzero_14n_getdiv(void);
extern int divzero_14n_div_via_alias(int **d);

int func_divzero_14_n(void) {
    int a = divzero_14n_getdiv();    /* possibly zero */
    int *p = &a;
    int **pp = &p;
    return divzero_14n_div_via_alias(pp);
}

/*************************************************************************************
函数名：func_divzero_14_y
合规性：合规
用例描述：lib.c guarantees a nonzero divisor before returning it, so the alias in
**************************************************************************************/
extern int divzero_14y_safe_divisor(void);

int func_divzero_14_y(void) {
    int a = divzero_14y_safe_divisor();
    int *p = &a;
    int *q = p;
    return 100 / (*q);	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_15_n
合规性：不合规
用例描述：lib.c writes an uncertain value through an out-pointer; main.c only
**************************************************************************************/
extern void divzero_15n_fill_divisor(int *out);

int func_divzero_15_n(void) {
    int a = 1;
    divzero_15n_fill_divisor(&a);      /* a becomes rand(), possibly 0 */
    int *slot = &a;
    int *alias = slot;     /* alias chain */
    return 100 / (*alias);  /* 不合规 */
}

/*************************************************************************************
函数名：func_divzero_15_y
合规性：合规
用例描述：getn() is an uncertain source, but the early guard makes the zero path
**************************************************************************************/
extern int divzero_15y_getn(void);

int func_divzero_15_y(void) {
    int a = divzero_15y_getn();
    int *p = &a;
    int *q = p;

    if (a == 0) {
        return -1;         /* bails out on the only dangerous value */
    }
    return 100 / (*q);	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_16_n
合规性：不合规
用例描述：DIVIDE_BY_ZERO_S case_016 bad
**************************************************************************************/
/* The zero assignment sits behind a real runtime branch, and the divide
 * goes through an alias chain rather than the variable itself. */
int func_divzero_16_n(void) {
    static volatile int divzero_16n_shrink_seed;
    int shrink = divzero_16n_shrink_seed;
    int divisor = rand();
    if (shrink) {
        divisor = 0;      /* reachable when shrink != 0 */
    }
    int *p = &divisor;
    int *q = p;
    return 1000 / (*q);  /* 不合规 */
}

/*************************************************************************************
函数名：func_divzero_16_y
合规性：合规
用例描述：DIVIDE_BY_ZERO_S case_016 good
**************************************************************************************/
/* Both branches of the (constant) flag path keep the object nonzero, and the
 * only zero write sits in a branch that constant folding removes. */
int func_divzero_16_y(void) {
    int width = 16;
    int *p = &width;
    int *q = p;

    if (width != 0) {
        return 128 / (*q);
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_divzero_17_n
合规性：不合规
用例描述：getdiv() returns an unchecked uncertain value; the divide reads it
**************************************************************************************/
extern int divzero_17n_getdiv(void);

int func_divzero_17_n(void) {
    int a = divzero_17n_getdiv();
    int *p = &a;
    int **pp = &p;
    return 250 / (**pp);  /* 不合规 */
}

/*************************************************************************************
函数名：func_divzero_17_y
合规性：合规
用例描述：read_scale() writes a strictly positive scale through the out-pointer, so
**************************************************************************************/
extern void divzero_17y_read_scale(int *out);

int func_divzero_17_y(void) {
    int scale = 0;
    int *p = &scale;
    int *q = p;

    divzero_17y_read_scale(&scale);
    return 1024 / (*q);	/* 合规 */
}
