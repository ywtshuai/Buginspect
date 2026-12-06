/*************************************************************************************
文件名：resource_leak_2.c
规则号：SAGA RESOURCE_LEAK_S
规则描述：文件使用后未关闭
级别：——
内容：RESOURCE_LEAK_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>

/* Opens a log stream and hands the handle straight back to the caller. */
/*************************************************************************************
函数名：resleak_1n_open_log
合规性：不合规
用例描述：跨文件，服务于 func_resleak_1_n
**************************************************************************************/
FILE *resleak_1n_open_log(void)
{
    return fopen("app.log", "w");
}

/* Opens the config stream and returns it to the caller. */
/*************************************************************************************
函数名：resleak_1y_open_config
合规性：合规
用例描述：跨文件，服务于 func_resleak_1_y
**************************************************************************************/
FILE *resleak_1y_open_config(void)
{
    return fopen("config.ini", "r");
}

/* Reads through whatever handle the caller passes. */
/*************************************************************************************
函数名：resleak_1y_config_read
合规性：合规
用例描述：跨文件，服务于 func_resleak_1_y
**************************************************************************************/
void resleak_1y_config_read(FILE *stream)
{
    fprintf(stream, "read\n");
}

/* Hands an appendable report stream to the caller. */
/*************************************************************************************
函数名：resleak_2n_open_report
合规性：不合规
用例描述：跨文件，服务于 func_resleak_2_n
**************************************************************************************/
FILE *resleak_2n_open_report(void)
{
    return fopen("report.csv", "a");
}

/* Provides the shared output stream. */
/*************************************************************************************
函数名：resleak_2y_open_trace
合规性：合规
用例描述：跨文件，服务于 func_resleak_2_y
**************************************************************************************/
FILE *resleak_2y_open_trace(void)
{
    return fopen("trace.log", "a");
}

/* Opens the input file; the stream is created in lib.c. */
/*************************************************************************************
函数名：resleak_3n_open_input
合规性：不合规
用例描述：跨文件，服务于 func_resleak_3_n
**************************************************************************************/
FILE *resleak_3n_open_input(void)
{
    return fopen("data.txt", "r");
}

/* Factory for the report stream used by the caller. */
/*************************************************************************************
函数名：resleak_3y_open_reporter
合规性：合规
用例描述：跨文件，服务于 func_resleak_3_y
**************************************************************************************/
FILE *resleak_3y_open_reporter(void)
{
    return fopen("report.out", "w");
}

/* Hands the caller the primary snapshot stream. */
/*************************************************************************************
函数名：resleak_4n_snapshot_open
合规性：不合规
用例描述：跨文件，服务于 func_resleak_4_n
**************************************************************************************/
FILE *resleak_4n_snapshot_open(void)
{
    return fopen("snapshot.dat", "r");
}

/* Opens the cache stream and reports whether it is usable. */
/*************************************************************************************
函数名：resleak_4y_cache_open
合规性：合规
用例描述：跨文件，服务于 func_resleak_4_y
**************************************************************************************/
FILE *resleak_4y_cache_open(void)
{
    return fopen("cache.tmp", "r");
}

/*************************************************************************************
函数名：resleak_4y_cache_ok
合规性：合规
用例描述：跨文件，服务于 func_resleak_4_y
**************************************************************************************/
int resleak_4y_cache_ok(FILE *f)
{
    return f != NULL;
}

/* Opens the audit trail that callers are expected to keep alive. */
/*************************************************************************************
函数名：resleak_5n_audit_open
合规性：不合规
用例描述：跨文件，服务于 func_resleak_5_n
**************************************************************************************/
FILE *resleak_5n_audit_open(void)
{
    return fopen("audit.log", "a");
}

/* Writes through whatever alias the caller supplied, never closes it. */
/*************************************************************************************
函数名：resleak_5n_audit_write
合规性：不合规
用例描述：跨文件，服务于 func_resleak_5_n
**************************************************************************************/
void resleak_5n_audit_write(FILE *target, const char *msg)
{
    fprintf(target, "%s\n", msg);
}
