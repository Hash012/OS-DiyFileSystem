#ifndef COMMON_H
#define COMMON_H

#include<stdbool.h>
#include<time.h>

#define MAX_USERS 100
#define MAX_NAME 32
#define MAX_PASSWORD 32
#define MAX_DISK (512*1024)
#define MAX_INPUT 1024

typedef struct FreeBlock{
    int start;
    int length;
    struct FreeBlock *next;
}FreeBlock;

typedef struct{
    char name[MAX_NAME];
    int start;
    int length;
    int maxLength;
    char permission[3];
    bool opened;
    time_t createdAt;
    time_t modifiedAt;
}FCB;

typedef struct iNode{
    FCB file;
    struct iNode *next;
}iNode;

typedef struct{
    char username[MAX_NAME];
    char password[MAX_PASSWORD];
    iNode *files;
}User;

extern char disk[MAX_DISK];
extern FreeBlock *freeList;//该变量用于维护一个链表，但本身的语义谨代表列表中的一个起点。
extern User users[MAX_USERS];
extern int userCount;
extern int currentUser;

#endif
