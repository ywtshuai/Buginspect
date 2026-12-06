/*************************************************************************************
文件名：resource_leak_2.h
规则号：SAGA RESOURCE_LEAK_S
规则描述：文件使用后未关闭
级别：——
内容：RESOURCE_LEAK_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef RESOURCE_LEAK_2_H
#define RESOURCE_LEAK_2_H

FILE *resleak_1n_open_log(void);
FILE *resleak_1y_open_config(void);
FILE *resleak_2n_open_report(void);
FILE *resleak_2y_open_trace(void);
FILE *resleak_3n_open_input(void);
FILE *resleak_3y_open_reporter(void);
FILE *resleak_4n_snapshot_open(void);
FILE *resleak_4y_cache_open(void);
FILE *resleak_5n_audit_open(void);
int resleak_4y_cache_ok(FILE *f);
void resleak_1y_config_read(FILE *stream);
void resleak_5n_audit_write(FILE *target, const char *msg);

#endif /* RESOURCE_LEAK_2_H */
