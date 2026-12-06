/*************************************************************************************
文件名：npd_common_2.c
规则号：SAGA NPD_COMMON_S
规则描述：空指针解引用
级别：——
内容：NPD_COMMON_S 规则的合规 / 不合规样例集合
**************************************************************************************/

struct npdcom_2y_S { int a; };

/*************************************************************************************
函数名：npdcom_2y_guarded_use
合规性：合规
用例描述：跨文件，服务于 func_npdcom_2_y
**************************************************************************************/
int npdcom_2y_guarded_use(struct npdcom_2y_S *p, int flag)
{
    struct npdcom_2y_S *q = p;
    if (q == 0)              /* callee-side guard */
    {
        return -1;
    }
    if (flag)
    {
        q->a = 1;            /* only reached when q is non-null */
    }
    return q->a;
}

struct npdcom_3n_S { int a; };

/*************************************************************************************
函数名：npdcom_3n_use
合规性：不合规
用例描述：跨文件，服务于 func_npdcom_3_n
**************************************************************************************/
int npdcom_3n_use(struct npdcom_3n_S *p)
{
    return p->a;             /* sink: p is null when called with q = 0 */  /* 不合规 */
}

struct npdcom_3y_S { int a; };

/*************************************************************************************
函数名：npdcom_3y_raw_use
合规性：合规
用例描述：跨文件，服务于 func_npdcom_3_y
**************************************************************************************/
int npdcom_3y_raw_use(struct npdcom_3y_S *p)
{
    return p->a;
}

struct npdcom_4n_S { int a; };

/*************************************************************************************
函数名：npdcom_4n_fetch
合规性：不合规
用例描述：跨文件，服务于 func_npdcom_4_n
**************************************************************************************/
int npdcom_4n_fetch(struct npdcom_4n_S *p)
{
    struct npdcom_4n_S *local = p;     /* local alias inside the callee */
    return local->a;         /* sink: local is null */  /* 不合规 */
}

struct npdcom_4y_S { int a; };

/*************************************************************************************
函数名：npdcom_4y_touch
合规性：合规
用例描述：跨文件，服务于 func_npdcom_4_y
**************************************************************************************/
int npdcom_4y_touch(struct npdcom_4y_S *p, int flag)
{
    struct npdcom_4y_S *r = p;
    int acc = 0;
    if (flag)
    {
        r->a = 5;            /* r points at main's stack object */
        acc = r->a;
    }
    return acc;
}

struct npdcom_5n_S { int a; };

extern int npdcom_5n_consume(struct npdcom_5n_S *p);

/*************************************************************************************
函数名：npdcom_5n_relay
合规性：不合规
用例描述：跨文件，服务于 func_npdcom_5_n
**************************************************************************************/
int npdcom_5n_relay(struct npdcom_5n_S *p)
{
    struct npdcom_5n_S *tmp = p;
    return npdcom_5n_consume(tmp);
}

struct npdcom_5y_S { int a; };

/*************************************************************************************
函数名：npdcom_5y_inspect
合规性：合规
用例描述：跨文件，服务于 func_npdcom_5_y
**************************************************************************************/
int npdcom_5y_inspect(struct npdcom_5y_S *p, int flag)
{
    struct npdcom_5y_S *q = p;
    if (flag)
    {
        return q->a;
    }
    return 0;
}
