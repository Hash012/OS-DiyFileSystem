#include <stdio.h>
#include "common.h"
#include "disk.h"
#include "shell.h"

/*
 * 这些全局变量只在 main.c 中定义一次。
 * 其他模块通过 common.h 中的 extern 声明访问它们。
 */
char disk[MAX_DISK];
FreeBlock *freeList = NULL;
User users[MAX_USERS];
int userCount = 0;
int currentUser = -1;

int main(void) {
    initDisk();
    printf("简单文件系统模拟程序启动。\n");
    printf("输入 help 查看命令帮助。\n");
    commandLoop();
    return 0;
}
