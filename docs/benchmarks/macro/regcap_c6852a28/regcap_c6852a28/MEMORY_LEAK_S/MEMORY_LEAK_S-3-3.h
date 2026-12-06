/*************************************************************************************
文件名：memory_leak_2.h
规则号：SAGA MEMORY_LEAK_S
规则描述：有效生存期后未释放内存
级别：——
内容：MEMORY_LEAK_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef MEMORY_LEAK_2_H
#define MEMORY_LEAK_2_H

char *memleak_12y_bind_alias(char *p, char **out);
char *memleak_13n_load_payload(int n);
char *memleak_13y_dup_handle(char *p);
char *memleak_14n_build_entry(int n);
char *memleak_15n_reacquire(char *p, int grow);
char *memleak_16y_share(char *p, char **out);
int *memleak_11n_helper_entry(void);
int *memleak_11y_helper_entry(void);
int *memleak_15y_pool_slot(void);
void memleak_12n_bind_block(char *p, char **alias);
void memleak_14y_dispose(char *p);
void memleak_15n_publish(char *p);
void memleak_16n_accumulate(int n, char **keep);

#endif /* MEMORY_LEAK_2_H */
