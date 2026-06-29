#ifndef DISK_H
#define DISK_H

#include "common.h"

void initDisk(void);
int allocateDisk(int size);
void freeDisk(int start,int length);
void mergeFreeBlocks(void);//不接受任何参数
void showDisk(void);

#endif