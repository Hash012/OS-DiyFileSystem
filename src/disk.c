#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "disk.h"

void initDisk(void){
    freeList=malloc(sizeof(FreeBlock));
    if(freeList==NULL){
        printf("初始化磁盘失败。\n");
        exit(1);
    }

    freeList->start=0;
    freeList->length=MAX_DISK;
    freeList->next=NULL;

    memset(disk,0,MAX_DISK);
}

int allocateDisk(int size){
    //采用 FF策略
    FreeBlock *current=freeList;
    FreeBlock *previous=NULL;

    while(current!=NULL){
        if(current->length>=size){
            int allocatedStart=current->start;
            
            current->start+=size;
            current->length-=size;

            if(current->length==0){
                if(previous==NULL){
                    freeList=current->next;
                }
                else{
                    previous->next=current->next;
                }
                free(current);
            }

            return allocatedStart;
        }

        previous=current;
        current=current->next;
    }
    return -1;//没有足够大的空闲区
}


void mergeFreeBlocks(void){
    FreeBlock *current=freeList;
    while(current!=NULL&&current->next!=NULL){
        if(current->start+current->length==current->next->start){
            FreeBlock *next=current->next;
            current->length+=next->length;
            current->next=next->next;
            free(next);
        }
        else{
            current=current->next;
        }
    }
}

void freeDisk(int start, int length){
    FreeBlock *newBlock=malloc(sizeof(FreeBlock));
    if(newBlock==NULL){
        printf("释放磁盘空间失败。\n");
        return;
    }

    newBlock->start=start;
    newBlock->length=length;
    newBlock->next=NULL;

    if(freeList==NULL||start<freeList->start){
        newBlock->next=freeList;
        freeList=newBlock;
    }
    else{
        FreeBlock *current=freeList;
        while(current->next!=NULL&&current->next->start<start){
            current=current->next;
        }

        newBlock->next=current->next;
        current->next=newBlock;
    }

    mergeFreeBlocks();
}


void showDisk(void){
    FreeBlock *current=freeList;
    int freeSize=0;

    printf("空闲区列表：\n");
    printf("%-12s %-12s\n","起始地址","长度");

    while(current!=NULL){
        printf("%-12d %-12d\n",current->start,current->length);
        freeSize+=current->length;
        current=current->next;
    }

    printf("总容量：%d 字节\n",MAX_DISK);
    printf("已用空间：%d 字节\n",MAX_DISK-freeSize);
    printf("空闲空间：%d 字节\n",freeSize);
}