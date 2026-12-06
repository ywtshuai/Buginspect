/*************************************************************************************
文件名：resource_leak_1.c
规则号：SAGA RESOURCE_LEAK_S
规则描述：文件使用后未关闭
级别：——
内容：RESOURCE_LEAK_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#include <stdio.h>
#include "RESOURCE_LEAK_S-3-3.h"

/*************************************************************************************
函数名：func_resleak_1_n
合规性：不合规
用例描述：RESOURCE_LEAK_S case_001 bad
**************************************************************************************/
extern FILE *resleak_1n_open_log(void);

/* The handle is created in lib.c.  main.c keeps it only through an alias
 * chain and never closes either name before returning. */
int func_resleak_1_n(void) {
    FILE *log = resleak_1n_open_log();  /* 不合规 */
    if (!log) return -1;

    FILE *sink = log;          /* alias: the original name is never used again */
    FILE *deep = sink;         /* second level of aliasing */
    fprintf(deep, "publish\n");

    return 0;                  /* no fclose on log / sink / deep */
}

/*************************************************************************************
函数名：func_resleak_1_y
合规性：合规
用例描述：RESOURCE_LEAK_S case_001 good
**************************************************************************************/
extern FILE *resleak_1y_open_config(void);
extern void resleak_1y_config_read(FILE *stream);

/* The handle comes from lib.c and is used only through an alias.  At first
 * glance the reset branch looks like an early return that leaks the stream,
 * but its condition is a compile-time constant, so the only reachable path
 * closes the resource through the alias. */
int func_resleak_1_y(void) {
    static volatile int resleak_1y_reset_seed;
    int reset = resleak_1y_reset_seed;
    FILE *cfg = resleak_1y_open_config();
    if (!cfg) return -1;

    FILE *handle = cfg;          /* alias: released below, original unused */
    int mode = 1;                /* constant: mode == 0 is folded away */

    if (mode == 0) {
        return -1;               /* unreachable -> cannot leak */
    }

    if (reset) {
        resleak_1y_config_read(handle);
    }
    fclose(handle);              /* every reachable path closes through alias */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_resleak_2_n
合规性：不合规
用例描述：RESOURCE_LEAK_S case_002 bad
**************************************************************************************/
extern FILE *resleak_2n_open_report(void);

/* Cross-file handle obtained from lib.c, touched only through an alias and
 * only inside a conditional branch; no path ever closes it. */
int func_resleak_2_n(void) {
    static volatile int resleak_2n_verbose_seed;
    int verbose = resleak_2n_verbose_seed;
    FILE *out = resleak_2n_open_report();  /* 不合规 */
    if (!out) return -1;

    FILE *h = out;             /* alias: "out" is never used again */
    if (verbose) {
        fprintf(h, "row\n");   /* use sits inside a runtime branch */
    }
    return 0;                  /* neither out nor h is closed */
}

/*************************************************************************************
函数名：func_resleak_2_y
合规性：合规
用例描述：RESOURCE_LEAK_S case_002 good
**************************************************************************************/
extern FILE *resleak_2y_open_trace(void);

/* The imported stream is never named at the close site: the resource is
 * released exclusively through an alias chain.  A checker that only matches
 * fclose(original_name) would raise a false positive here. */
int func_resleak_2_y(void) {
    static volatile unsigned long resleak_2y_msg_seed;
    const char * msg = (const char *)(unsigned long)resleak_2y_msg_seed;
    FILE *trace = resleak_2y_open_trace();
    if (!trace) return -1;

    FILE *t1 = trace;            /* first alias */
    FILE *t2 = t1;               /* second alias: only this one is closed */

    fprintf(t2, "%s\n", msg);
    fclose(t2);                  /* alias close releases the same object */
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_resleak_3_n
合规性：不合规
用例描述：RESOURCE_LEAK_S case_003 bad
**************************************************************************************/
extern FILE *resleak_3n_open_input(void);

/* Two resources live at once: an imported stream kept only through an alias
 * and a local output stream.  The local one is released, the aliased import
 * is not, so the leak is reachable only via the alias name. */
int func_resleak_3_n(void) {
    FILE *in = resleak_3n_open_input();  /* 不合规 */
    if (!in) return -1;

    FILE *src = in;                        /* alias: "in" is never closed */
    FILE *dst = fopen("merged.txt", "w");  /* local resource, closed below */
    if (!dst) return -1;

    fprintf(dst, "merged\n");
    fclose(dst);
    return 0;                              /* src (== in) leaks */
}

/*************************************************************************************
函数名：func_resleak_3_y
合规性：合规
用例描述：RESOURCE_LEAK_S case_003 good
**************************************************************************************/
extern FILE *resleak_3y_open_reporter(void);

/* Both runtime paths release the imported resource, each through a different
 * alias.  No path leaves the stream open, so a leak report would be spurious. */
int func_resleak_3_y(void) {
    static volatile int resleak_3y_detailed_seed;
    int detailed = resleak_3y_detailed_seed;
    FILE *rep = resleak_3y_open_reporter();
    if (!rep) return -1;

    FILE *full = rep;            /* alias used on the detailed path */
    FILE *brief = rep;           /* alias used on the terse path */

    if (detailed) {
        fprintf(full, "detailed\n");
        fclose(full);
        return 0;
    }

    fprintf(brief, "brief\n");
    fclose(brief);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_resleak_4_n
合规性：不合规
用例描述：RESOURCE_LEAK_S case_004 bad
**************************************************************************************/
extern FILE *resleak_4n_snapshot_open(void);

/* Cross-file stream is aliased into a helper name, then the original name is
 * rebound to a fresh fopen.  Only the rebound handle is closed, so the very
 * first resource (reachable solely through the alias) leaks. */
int func_resleak_4_n(void) {
    FILE *primary = resleak_4n_snapshot_open();  /* 不合规 */
    if (!primary) return -1;

    FILE *keep = primary;            /* alias holds the first resource */
    primary = fopen("overlay.dat", "r");   /* rebinding abandons the first */
    if (!primary) return -1;

    fprintf(primary, "read\n");
    fclose(primary);                 /* "keep" is never closed */
    return 0;
}

/*************************************************************************************
函数名：func_resleak_4_y
合规性：合规
用例描述：RESOURCE_LEAK_S case_004 good
**************************************************************************************/
extern FILE *resleak_4y_cache_open(void);
extern int resleak_4y_cache_ok(FILE *f);

/* The early return that would drop the aliased handle is guarded by a
 * constant, so it is dead code; the live path always closes the resource. */
int func_resleak_4_y(void) {
    FILE *cache = resleak_4y_cache_open();
    if (!cache) return -1;

    FILE *c = cache;             /* alias; original name never reused */
    int dead = 0;                /* constant guard */

    if (!resleak_4y_cache_ok(c)) {
        return -1;               /* always false here */
    }

    if (dead) {
        return 0;                /* unreachable: would have leaked c */
    }

    fclose(c);
    return 0;	/* 合规 */
}

/*************************************************************************************
函数名：func_resleak_5_n
合规性：不合规
用例描述：RESOURCE_LEAK_S case_005 bad
**************************************************************************************/
extern FILE *resleak_5n_audit_open(void);
extern void resleak_5n_audit_write(FILE *target, const char *msg);

/* The stream is created in lib.c and written to via a lib.c sink, but the
 * caller only ever holds aliases and never closes the resource. */
int func_resleak_5_n(void) {
    static volatile int resleak_5n_level_seed;
    int level = resleak_5n_level_seed;
    FILE *audit = resleak_5n_audit_open();  /* 不合规 */
    if (!audit) return -1;

    FILE *mirror = audit;             /* alias handed to the sink */
    if (level > 0) {
        resleak_5n_audit_write(mirror, "event");
    }
    return 0;                         /* audit / mirror never closed */
}
