/*************************************************************************************
文件名：use_after_free_2.h
规则号：SAGA USE_AFTER_FREE_S
规则描述：释放后使用
级别：——
内容：USE_AFTER_FREE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef USE_AFTER_FREE_2_H
#define USE_AFTER_FREE_2_H

void uaf_11n_release_buffer(int *buf);
void uaf_11y_release_buffer(int **buf);
void uaf_12n_helper_entry(int *p);
void uaf_12y_helper_entry(int *p);

#endif /* USE_AFTER_FREE_2_H */
