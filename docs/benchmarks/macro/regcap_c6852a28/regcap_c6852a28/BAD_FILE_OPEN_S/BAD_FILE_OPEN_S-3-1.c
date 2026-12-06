/*************************************************************************************
文件名：bad_file_open_1.c
规则号：SAGA BAD_FILE_OPEN_S
规则描述：关闭打开失败的文件
级别：——
内容：BAD_FILE_OPEN_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include "BAD_FILE_OPEN_S-3-3.h"

/*************************************************************************************
函数名：func_bfopen_1_n
合规性：不合规
用例描述：BAD_FILE_OPEN_S case_001 bad
**************************************************************************************/
FILE *bfopen_1n_bfo_open_status(void);

/* 句柄经别名 g 传递到关闭动作，全程未判断 fopen 是否成功 */
int func_bfopen_1_n(void) {
    FILE *f = bfopen_1n_bfo_open_status();
    FILE *g = f;
    fclose(g);  /* 不合规 */
    return 0;
}

/*************************************************************************************
函数名：func_bfopen_1_y
合规性：合规
用例描述：BAD_FILE_OPEN_S case_001 good
**************************************************************************************/
FILE *bfopen_1y_bfo_open_status(void);
FILE *bfopen_1y_bfo_alias(FILE *h);

/*
 * verbose 级别是编译期常量 0，因此关闭别名的分支被常量折叠后不可达。
 * 该关闭点永远不会在 fopen 失败的情况下执行。
 */
int func_bfopen_1_y(void) {
    int verbose = 0;
    FILE *f = bfopen_1y_bfo_open_status();
    FILE *g = bfopen_1y_bfo_alias(f);
    if (verbose)
    {
        fclose(g);
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_bfopen_2_n
合规性：不合规
用例描述：BAD_FILE_OPEN_S case_002 bad
**************************************************************************************/
FILE *bfopen_2n_bfo_open_status(void);
FILE *bfopen_2n_bfo_forward(FILE *h);

/* 打开结果先经过转发函数形成别名链，再在未判空的情况下关闭 */
int func_bfopen_2_n(void) {
    FILE *f = bfopen_2n_bfo_open_status();
    FILE *g = bfopen_2n_bfo_forward(f);
    FILE *h = g;
    fclose(h);  /* 不合规 */
    return 0;
}

/*************************************************************************************
函数名：func_bfopen_2_y
合规性：合规
用例描述：BAD_FILE_OPEN_S case_002 good
**************************************************************************************/
FILE *bfopen_2y_bfo_open_status(void);

/*
 * f、g、h 是同一 FILE 对象的三条别名。
 * 对别名 g 的判空已经覆盖了打开失败的情形，
 * 因此通过别名 h 关闭时该句柄必然非空。
 */
int func_bfopen_2_y(void) {
    FILE *f = bfopen_2y_bfo_open_status();
    FILE *g = f;
    FILE *h = f;
    if (!g)
    {
        return -1;
    }
    fclose(h);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_bfopen_3_n
合规性：不合规
用例描述：BAD_FILE_OPEN_S case_003 bad
**************************************************************************************/
struct bfopen_3n_bfo_cfg {
    FILE *fp;
    int flags;
};

FILE *bfopen_3n_bfo_open_status(void);
FILE *bfopen_3n_bfo_bind(struct bfopen_3n_bfo_cfg *c, FILE *h);

/* 结构体字段别名承载打开失败的句柄，随后未判空直接关闭 */
int func_bfopen_3_n(void) {
    struct bfopen_3n_bfo_cfg cfg;
    FILE *f = bfopen_3n_bfo_open_status();
    FILE *g = bfopen_3n_bfo_bind(&cfg, f);
    fclose(g);  /* 不合规 */
    return 0;
}

/*************************************************************************************
函数名：func_bfopen_3_y
合规性：合规
用例描述：BAD_FILE_OPEN_S case_003 good
**************************************************************************************/
FILE *bfopen_3y_bfo_open_safe(void);
FILE *bfopen_3y_bfo_alias(FILE *h);

int func_bfopen_3_y(void) {
    FILE *f = bfopen_3y_bfo_open_safe();
    FILE *g = bfopen_3y_bfo_alias(f);
    fclose(g);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_bfopen_4_n
合规性：不合规
用例描述：BAD_FILE_OPEN_S case_004 bad
**************************************************************************************/
FILE *bfopen_4n_bfo_open_status(void);
FILE *bfopen_4n_bfo_open_log(void);

/* 别名在两条路径上都被重新指向另一次 fopen 的结果，关闭点仍未判空 */
int func_bfopen_4_n(void) {
    static volatile int bfopen_4n_argc_seed;
    int argc = bfopen_4n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    FILE *f = bfopen_4n_bfo_open_status();
    FILE *g = f;
    if (argc > 1)
    {
        g = bfopen_4n_bfo_open_log();
    }
    else
    {
        g = bfopen_4n_bfo_open_status();
    }
    fclose(g);  /* 不合规 */
    return 0;
}

/*************************************************************************************
函数名：func_bfopen_4_y
合规性：合规
用例描述：BAD_FILE_OPEN_S case_004 good
**************************************************************************************/
FILE *bfopen_4y_bfo_open_status(void);
FILE *bfopen_4y_bfo_alias(FILE *h);

/*
 * 别名 g 在 if 分支被判空并提前 return，
 * else 分支中 g 已确定为非空，关闭路径安全。
 */
int func_bfopen_4_y(void) {
    FILE *f = bfopen_4y_bfo_open_status();
    FILE *g = f;
    if (g == 0)
    {
        return -1;
    }
    else
    {
        g = bfopen_4y_bfo_alias(g);
        fclose(g);
    }
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_bfopen_5_n
合规性：不合规
用例描述：BAD_FILE_OPEN_S case_005 bad
**************************************************************************************/
FILE *bfopen_5n_bfo_open_report(void);
FILE *bfopen_5n_bfo_alias(FILE *h);

/* 别名句柄在嵌套条件分支中被关闭，打开失败路径未做任何判空 */
int func_bfopen_5_n(void) {
    static volatile int bfopen_5n_argc_seed;
    int argc = bfopen_5n_argc_seed + 2;
    char *argv[2] = {(char *)0, (char *)"1"};
    FILE *f = bfopen_5n_bfo_open_report();
    FILE *g = bfopen_5n_bfo_alias(f);
    if (argc > 0)
    {
        if (argc > 1)
        {
            fclose(g);  /* 不合规 */
        }
    }
    return 0;
}

/*************************************************************************************
函数名：func_bfopen_5_y
合规性：合规
用例描述：BAD_FILE_OPEN_S case_005 good
**************************************************************************************/
FILE *bfopen_5y_bfo_open_status(void);
FILE *bfopen_5y_bfo_alias(FILE *h);

/*
 * 关闭别名的条件位掩码恒为 0（掩码变量由常量初始化且从未被修改），
 * 该分支不可达，关闭动作不会在打开失败时执行。
 */
int func_bfopen_5_y(void) {
    unsigned mask = 0u;
    FILE *f = bfopen_5y_bfo_open_status();
    FILE *g = bfopen_5y_bfo_alias(f);
    if (mask & 4u)
    {
        fclose(g);
    }
    return 0;	/* 合规 */
}
