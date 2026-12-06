/*************************************************************************************
文件名：umaf_uexpfile_2.h
规则号：SAGA UMAF_UEXPFILE_S
规则描述：使用过期的文件描述符
级别：——
内容：UMAF_UEXPFILE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef UMAF_UEXPFILE_2_H
#define UMAF_UEXPFILE_2_H

int umaf_4n_emit_late(FILE *out);
int umaf_4y_emit(FILE *out);
void umaf_1n_close_stream(FILE *fp);
void umaf_1y_close_if_wanted(FILE *fp, int do_close);
void umaf_2n_release_stream(FILE *fp);
void umaf_2y_close_stream(FILE *fp);
void umaf_3n_drop_stream(FILE *fp);
void umaf_3y_release_stream(FILE *fp);
void umaf_5n_close_stream(FILE *fp);
void umaf_5y_close_stream(FILE *fp);

#endif /* UMAF_UEXPFILE_2_H */
