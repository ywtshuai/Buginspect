/*************************************************************************************
文件名：umaf_uexpfile_2.c
规则号：SAGA UMAF_UEXPFILE_S
规则描述：使用过期的文件描述符
级别：——
内容：UMAF_UEXPFILE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>

/* lib.c helper: unconditionally releases the stream it is handed.  After this
 * returns the descriptor behind fp is expired (closed). */
/*************************************************************************************
函数名：umaf_1n_close_stream
合规性：不合规
用例描述：跨文件，服务于 func_umaf_1_n
**************************************************************************************/
void umaf_1n_close_stream(FILE *fp)
{
    if (fp != NULL)
    {
        fclose(fp);
    }
}

/* lib.c helper: closes the stream only when do_close is non-zero.  With a
 * constant-zero argument the close is never performed. */
/*************************************************************************************
函数名：umaf_1y_close_if_wanted
合规性：合规
用例描述：跨文件，服务于 func_umaf_1_y
**************************************************************************************/
void umaf_1y_close_if_wanted(FILE *fp, int do_close)
{
    if (do_close)
    {
        fclose(fp);
    }
}

/* lib.c helper: releases the stream unconditionally. */
/*************************************************************************************
函数名：umaf_2n_release_stream
合规性：不合规
用例描述：跨文件，服务于 func_umaf_2_n
**************************************************************************************/
void umaf_2n_release_stream(FILE *fp)
{
    fclose(fp);
}

/* lib.c helper: closes the stream it is handed. */
/*************************************************************************************
函数名：umaf_2y_close_stream
合规性：合规
用例描述：跨文件，服务于 func_umaf_2_y
**************************************************************************************/
void umaf_2y_close_stream(FILE *fp)
{
    fclose(fp);
}

/* lib.c helper: drops the stream through whatever handle it receives. */
/*************************************************************************************
函数名：umaf_3n_drop_stream
合规性：不合规
用例描述：跨文件，服务于 func_umaf_3_n
**************************************************************************************/
void umaf_3n_drop_stream(FILE *fp)
{
    fclose(fp);
}

/* lib.c helper: releases the incoming stream. */
/*************************************************************************************
函数名：umaf_3y_release_stream
合规性：合规
用例描述：跨文件，服务于 func_umaf_3_y
**************************************************************************************/
void umaf_3y_release_stream(FILE *fp)
{
    fclose(fp);
}

/*
 * lib.c sink: writes to the stream it is given.  The caller is responsible for
 * passing a live descriptor, but here it passes one that was already closed.
 */
/*************************************************************************************
函数名：umaf_4n_emit_late
合规性：不合规
用例描述：跨文件，服务于 func_umaf_4_n
**************************************************************************************/
int umaf_4n_emit_late(FILE *out)
{
    return fprintf(out, "late in lib\n");  /* 不合规 */
}

/*
 * lib.c helper: performs the I/O on the stream it is given.  It never closes
 * anything, so the caller's descriptor stays valid across the call.
 */
/*************************************************************************************
函数名：umaf_4y_emit
合规性：合规
用例描述：跨文件，服务于 func_umaf_4_y
**************************************************************************************/
int umaf_4y_emit(FILE *out)
{
    return fprintf(out, "live\n");
}

/* lib.c helper: closes the stream passed in. */
/*************************************************************************************
函数名：umaf_5n_close_stream
合规性：不合规
用例描述：跨文件，服务于 func_umaf_5_n
**************************************************************************************/
void umaf_5n_close_stream(FILE *fp)
{
    fclose(fp);
}

/* lib.c helper: closes the stream passed in. */
/*************************************************************************************
函数名：umaf_5y_close_stream
合规性：合规
用例描述：跨文件，服务于 func_umaf_5_y
**************************************************************************************/
void umaf_5y_close_stream(FILE *fp)
{
    fclose(fp);
}
