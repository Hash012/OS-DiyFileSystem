#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "file.h"
#include "user.h"
#include "disk.h"

iNode *findFile(const char *filename) {
    if (currentUser == -1) {
        return NULL;
    }
    iNode *current = users[currentUser].files;
    while (current != NULL) {
        if (strcmp(current->file.name, filename) == 0) {
        return current;
    }
    current = current->next;
    }
    return NULL;
}

bool isValidPermission(const char *permission) {
    return strcmp(permission, "r") == 0 ||
        strcmp(permission, "w") == 0 ||
        strcmp(permission, "rw") == 0;
}

bool canRead(const char *permission) {
    return strchr(permission, 'r') != NULL;
}

bool canWrite(const char *permission) {
    return strchr(permission, 'w') != NULL;
}


void createFile(const char *filename, int maxLength, const char *permission) {
    if (!requireLogin()) {
        return;
    }

    if (findFile(filename) != NULL) {
        printf("文件已存在。\n");
        return;
    }


    if (maxLength <= 0) {
        printf("文件最大长度必须大于 0。\n");
        return;
    }

    if (!isValidPermission(permission)) {
        printf("权限必须是 r、w 或 rw。\n");
        return;
    }

    int start = allocateDisk(maxLength);
    if (start == -1) {
        printf("磁盘空间不足。\n");
        return;
    }

    iNode *node = malloc(sizeof(iNode));
    if (node == NULL) {
        freeDisk(start, maxLength);
        printf("创建文件失败。\n");
        return;
    }

    strcpy(node->file.name,filename);
    node->file.start = start;
    node->file.length = 0;
    node->file.maxLength = maxLength;
    strcpy(node->file.permission, permission);
    node->file.opened = false;
    node->file.createdAt = time(NULL);
    node->file.modifiedAt = node->file.createdAt;
    //头插入法
    node->next = users[currentUser].files;
    users[currentUser].files = node;

    printf("文件 %s 创建成功，起始地址：%d。\n", filename, start);

}

void listFiles(void) {
    if (!requireLogin()) {
        return;
    }

    iNode *current = users[currentUser].files;
    
    printf("当前用户：%s\n", users[currentUser].username);
    printf("%-16s %-10s %-8s %-10s %-10s %-8s\n",
"文件名", "物理地址", "保护码", "长度", "最大长度", "状态");

    while (current != NULL) {
        printf("%-16s %-10d %-8s %-10d %-10d %-8s\n",
            current->file.name,
            current->file.start,
            current->file.permission,
            current->file.length,
            current->file.maxLength,
            current->file.opened ? "打开" : "关闭");
        current = current->next;
    }
}


void openFile(const char *filename) {
    if (!requireLogin()) {
        return;
    }
    iNode *node = findFile(filename);
    if (node == NULL) {
        printf("文件不存在。\n");
        return;
    }
    if (node->file.opened) {
        printf("文件已经打开。\n");
        return;
    }
    node->file.opened = true;
    printf("文件 %s 打开成功。\n", filename);
}

void closeFile(const char *filename) {
    if (!requireLogin()) {
        return;
    }

    iNode *node = findFile(filename);
    if (node == NULL) {
        printf("文件不存在。\n");
        return;
    }

    if (!node->file.opened) {
        printf("文件尚未打开。\n");
        return;
    }

    node->file.opened = false;
    printf("文件 %s 已关闭。\n", filename);
}


void writeFile(const char *filename, const char *content) {
    if (!requireLogin()) {
        return;
    }

    iNode *node = findFile(filename);
    
    if (node == NULL) {
        printf("文件不存在。\n");
        return;
    }

    if (!node->file.opened) {
        printf("文件未打开，不能写入。\n");
        return;
    }

    if (!canWrite(node->file.permission)) {
        printf("文件没有写权限。\n");
        return;
    }
    
    int contentLength = strlen(content);
    if (contentLength > node->file.maxLength) {
        printf("写入内容超过文件最大长度。\n");
        return;
    }

    memcpy(&disk[node->file.start], content, contentLength);
    node->file.length = contentLength;
    node->file.modifiedAt = time(NULL);

    printf("写入成功，写入 %d 字节。\n", contentLength);
}


void readFile(const char *filename) {
    if (!requireLogin()) {
        return;
    }
    iNode *node = findFile(filename);
    if (node == NULL) {
        printf("文件不存在。\n");
        return;
    }
    if (!node->file.opened) {
        printf("文件未打开，不能读取。\n");
        return;
    }
    if (!canRead(node->file.permission)) {
        printf("文件没有读权限。\n");
        return;
    }
    printf("文件内容：");
    for (int i = 0; i < node->file.length; i++) {
        putchar(disk[node->file.start + i]);
    }
    printf("\n");
}



void deleteFile(const char *filename) {
    if (!requireLogin()) {
        return;
    }
    iNode *current = users[currentUser].files;
    iNode *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->file.name, filename) == 0) {
            if (current->file.opened) {
                printf("文件已打开，请先关闭再删除。\n");
            return;
            }
            if (previous == NULL) {
                users[currentUser].files = current->next;//删除头节点
            } 
            else {
                previous->next = current->next;//删除中间节点
            }
            freeDisk(current->file.start, current->file.maxLength);
            printf("文件 %s 删除成功。\n", filename);
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
    printf("文件不存在。\n");
}



void changePermission(const char *filename, const char *permission) {
    if (!requireLogin()) {
        return;
    }

    if (!isValidPermission(permission)) {
        printf("权限必须是 r、w 或 rw。\n");
        return;
    }

    iNode *node = findFile(filename);
    if (node == NULL) {
        printf("文件不存在。\n");
        return;
    }

    strcpy(node->file.permission, permission);
    node->file.modifiedAt = time(NULL);

    printf("文件 %s 权限已修改为 %s。\n", filename, permission);
}