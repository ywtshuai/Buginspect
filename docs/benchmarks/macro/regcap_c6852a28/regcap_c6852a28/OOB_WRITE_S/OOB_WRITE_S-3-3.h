/*************************************************************************************
文件名：oob_write_2.h
规则号：SAGA OOB_WRITE_S
规则描述：越界写入
级别：——
内容：OOB_WRITE_S 规则的合规 / 不合规样例集合
**************************************************************************************/

#ifndef OOB_WRITE_2_H
#define OOB_WRITE_2_H

int oobw_14n_next_slot(void);
int oobw_14y_next_slot(void);
int oobw_15n_helper_entry(int base);
int oobw_15y_helper_entry(int base);

#endif /* OOB_WRITE_2_H */
