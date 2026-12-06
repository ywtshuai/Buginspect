/*************************************************************************************
文件名：umaf_uexpfile_1.c
规则号：SAGA UMAF_UEXPFILE_S
规则描述：使用过期的文件描述符
级别：——
内容：UMAF_UEXPFILE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include "UMAF_UEXPFILE_S-3-3.h"

/*************************************************************************************
函数名：func_umaf_1_n
合规性：不合规
用例描述：UMAF_UEXPFILE_S case_001 bad
**************************************************************************************/
extern void umaf_1n_close_stream(FILE *fp);

/*
 * UMAF_UEXPFILE_S_P01: cross-file + aliasing.
 * main.c opens the stream and takes a second alias g.  One alias is handed to
 * the lib.c helper, which closes the underlying descriptor; the later write
 * goes through the *other* alias, i.e. through an expired FILE*.
 */
int func_umaf_1_n(void) {
    FILE *f = fopen("p01.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *g = f;   /* g aliases exactly the same stream as f */

    umaf_1n_close_stream(f);   /* lib.c: fclose(f) -> both f and g expire */

    fprintf(g, "late write\n");   /* sink: write through expired alias g */  /* 不合规 */
    return 0;
}

/*************************************************************************************
函数名：func_umaf_1_y
合规性：合规
用例描述：UMAF_UEXPFILE_S case_001 good
**************************************************************************************/
extern void umaf_1y_close_if_wanted(FILE *fp, int do_close);

/*
 * UMAF_UEXPFILE_S_N01 (negative): path condition makes the close unreachable.
 * The close lives behind a constant-false guard inside lib.c, so the descriptor
 * is still live when main.c writes through the alias chain.  Must stay silent.
 */
int func_umaf_1_y(void) {
    FILE *f = fopen("n01.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *g = f;   /* alias chain f -> g */

    umaf_1y_close_if_wanted(g, 0);   /* guard is constant false: fclose is dead code */

    fprintf(f, "still open\n");   /* legitimate: the stream was never closed */
    fclose(f);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_umaf_2_n
合规性：不合规
用例描述：UMAF_UEXPFILE_S case_002 bad
**************************************************************************************/
extern void umaf_2n_release_stream(FILE *fp);

/*
 * UMAF_UEXPFILE_S_P02: cross-file, no aliasing.
 * The close happens inside the lib.c helper; main.c then uses the handle in a
 * branch that is reachable at runtime.
 */
int func_umaf_2_n(void) {
    static volatile int umaf_2n_count_seed;
    int count = umaf_2n_count_seed;
    FILE *f = fopen("p02.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    umaf_2n_release_stream(f);   /* fclose(f) is performed inside lib.c */

    if (count > 0)
    {
        fputc('x', f);   /* sink: expired f used on a reachable path */  /* 不合规 */
    }
    return 0;
}

/*************************************************************************************
函数名：func_umaf_2_y
合规性：合规
用例描述：UMAF_UEXPFILE_S case_002 good
**************************************************************************************/
extern void umaf_2y_close_stream(FILE *fp);

/*
 * UMAF_UEXPFILE_S_N02 (negative): the alias is re-pointed before use.
 * g initially aliases f, but it is reassigned to a freshly opened *different*
 * stream.  The close only expires f, while the later write goes through g,
 * which is a live descriptor.  Must stay silent.
 */
int func_umaf_2_y(void) {
    FILE *f = fopen("n02_a.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *g = f;   /* g aliases f ... */

    g = fopen("n02_b.txt", "w+");   /* ... but is re-pointed to a new stream */
    if (g == NULL)
    {
        fclose(f);
        return -1;
    }

    umaf_2y_close_stream(f);   /* f expires here; g is unaffected */

    fprintf(g, "g is alive\n");   /* safe: g is not the closed stream */
    fclose(g);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_umaf_3_n
合规性：不合规
用例描述：UMAF_UEXPFILE_S case_003 bad
**************************************************************************************/
extern void umaf_3n_drop_stream(FILE *fp);

/*
 * UMAF_UEXPFILE_S_P03: cross-file + aliasing + conditional use.
 * The close is performed through alias g by the lib.c helper, while the two
 * subsequent uses go through the original handle f.  Both branches are
 * reachable at runtime.
 */
int func_umaf_3_n(void) {
    static volatile int umaf_3n_flag_seed;
    int flag = umaf_3n_flag_seed;
    FILE *f = fopen("p03.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *g = f;   /* g aliases f */

    umaf_3n_drop_stream(g);   /* close through alias g -> f expires as well */

    if (flag)
    {
        fprintf(f, "one\n");   /* sink: expired f on the true branch */  /* 不合规 */
    }
    else
    {
        fflush(f);   /* sink: expired f on the false branch */  /* 不合规 */
    }
    return 0;
}

/*************************************************************************************
函数名：func_umaf_3_y
合规性：合规
用例描述：UMAF_UEXPFILE_S case_003 good
**************************************************************************************/
extern void umaf_3y_release_stream(FILE *fp);

/*
 * UMAF_UEXPFILE_S_N03 (negative): the stream is reopened before use.
 * Both aliases expire when lib.c closes the original stream, but main.c opens
 * a brand new stream and re-points both f and the alias at it before any I/O.
 * The descriptor used at the sink is therefore live.  Must stay silent.
 */
int func_umaf_3_y(void) {
    FILE *f = fopen("n03_a.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *g = f;   /* alias of the original stream */

    umaf_3y_release_stream(f);   /* original stream is closed in lib.c */

    f = fopen("n03_b.txt", "w+");   /* fresh stream */
    if (f == NULL)
    {
        return -1;
    }
    g = f;   /* alias re-pointed at the fresh stream */

    fprintf(g, "reopened\n");   /* safe: g now tracks the reopened stream */
    fclose(f);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_umaf_4_n
合规性：不合规
用例描述：UMAF_UEXPFILE_S case_004 bad
**************************************************************************************/
extern int umaf_4n_emit_late(FILE *out);

/*
 * UMAF_UEXPFILE_S_P04: cross-file sink + aliasing.
 * main.c closes the stream and then passes a previously taken alias into the
 * lib.c writer, so the expired descriptor is used inside the callee.
 */
int func_umaf_4_n(void) {
    FILE *f = fopen("p04.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *alias = f;   /* alias of the open stream */

    fclose(f);   /* both f and alias now refer to a closed stream */

    return umaf_4n_emit_late(alias);   /* expired descriptor crosses into lib.c */
}

/*************************************************************************************
函数名：func_umaf_4_y
合规性：合规
用例描述：UMAF_UEXPFILE_S case_004 good
**************************************************************************************/
extern int umaf_4y_emit(FILE *out);

/*
 * UMAF_UEXPFILE_S_N04 (negative): every use happens before the close.
 * main.c opens the stream, routes the write through an alias in a conditional
 * path, and only closes at the very end.  The close is the last touching
 * operation, so no descriptor is used after it.  Must stay silent.
 */
int func_umaf_4_y(void) {
    static volatile int umaf_4y_flag_seed;
    int flag = umaf_4y_flag_seed;
    FILE *f = fopen("n04.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *g = f;   /* alias used for the write */

    if (flag)
    {
        umaf_4y_emit(g);   /* use while the stream is still open */
    }
    else
    {
        fprintf(f, "open\n");   /* use while the stream is still open */
    }

    fclose(f);   /* close happens last, nothing is used afterwards */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_umaf_5_n
合规性：不合规
用例描述：UMAF_UEXPFILE_S case_005 bad
**************************************************************************************/
extern void umaf_5n_close_stream(FILE *fp);

/*
 * UMAF_UEXPFILE_S_P05: cross-file + alias chain.
 * f is propagated through two aliases (a then b); lib.c closes the stream
 * through the chain tip b, and main.c afterwards uses both f and a, which are
 * expired by the very same fclose.
 */
int func_umaf_5_n(void) {
    static volatile int umaf_5n_flag_seed;
    int flag = umaf_5n_flag_seed;
    FILE *f = fopen("p05.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *a = f;   /* alias level 1 */
    FILE *b = a;   /* alias level 2, same stream */

    umaf_5n_close_stream(b);   /* closes the shared descriptor through the chain */

    if (flag)
    {
        fprintf(a, "late via a\n");   /* sink: expired alias a */  /* 不合规 */
    }
    else
    {
        fprintf(f, "late via f\n");   /* sink: expired original f */  /* 不合规 */
    }
    return 0;
}

/*************************************************************************************
函数名：func_umaf_5_y
合规性：合规
用例描述：UMAF_UEXPFILE_S case_005 good
**************************************************************************************/
extern void umaf_5y_close_stream(FILE *fp);

/*
 * UMAF_UEXPFILE_S_N05 (negative): close and use sit in a constant-false branch.
 * The whole suspicious sequence (alias close followed by a write) is dead code,
 * and the real, executed path only closes the stream at the end.  Must stay
 * silent.
 */
int func_umaf_5_y(void) {
    static volatile int umaf_5y_flag_seed;
    int flag = umaf_5y_flag_seed;
    FILE *f = fopen("n05.txt", "w+");
    if (f == NULL)
    {
        return -1;
    }

    FILE *g = f;   /* alias */

    if (0)   /* constant false: the body is unreachable */
    {
        umaf_5y_close_stream(g);          /* never executed */
        fprintf(f, "dead\n");     /* never executed */
    }

    if (flag)
    {
        fprintf(f, "alive\n");   /* executed while the stream is still open */
    }

    fclose(f);   /* the only close on a feasible path, and it is last */
    return 0;	/* 合规 */
}
