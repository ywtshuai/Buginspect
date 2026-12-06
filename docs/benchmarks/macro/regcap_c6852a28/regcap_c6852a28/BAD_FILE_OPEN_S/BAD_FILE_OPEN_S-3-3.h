/*************************************************************************************
文件名：bad_file_open_2.h
规则号：SAGA BAD_FILE_OPEN_S
规则描述：关闭打开失败的文件
级别：——
内容：BAD_FILE_OPEN_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef BAD_FILE_OPEN_2_H
#define BAD_FILE_OPEN_2_H

struct bfopen_3n_bfo_cfg;

FILE *bfopen_1n_bfo_open_status(void);
FILE *bfopen_1y_bfo_alias(FILE *h);
FILE *bfopen_1y_bfo_open_status(void);
FILE *bfopen_2n_bfo_forward(FILE *h);
FILE *bfopen_2n_bfo_open_status(void);
FILE *bfopen_2y_bfo_alias(FILE *h);
FILE *bfopen_2y_bfo_open_cfg(const char *path);
FILE *bfopen_2y_bfo_open_status(void);
FILE *bfopen_3n_bfo_bind(struct bfopen_3n_bfo_cfg *c, FILE *h);
FILE *bfopen_3n_bfo_open_status(void);
FILE *bfopen_3y_bfo_alias(FILE *h);
FILE *bfopen_3y_bfo_open_safe(void);
FILE *bfopen_4n_bfo_open_log(void);
FILE *bfopen_4n_bfo_open_status(void);
FILE *bfopen_4y_bfo_alias(FILE *h);
FILE *bfopen_4y_bfo_open_status(void);
FILE *bfopen_5n_bfo_alias(FILE *h);
FILE *bfopen_5n_bfo_open_report(void);
FILE *bfopen_5y_bfo_alias(FILE *h);
FILE *bfopen_5y_bfo_open_status(void);

#endif /* BAD_FILE_OPEN_2_H */
