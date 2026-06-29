#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shell.h"
#include "common.h"
#include "user.h"
#include "file.h"
#include "disk.h"

void showHelp(void) {
    printf("可用命令：\n");
    printf("  help\n");
    printf("  useradd <用户名> <密码>\n");
    printf("  login <用户名> <密码>\n");
    printf("  logout\n");
    printf("  dir\n");
    printf("  create <文件名> <最大长度> <权限:r|w|rw>\n");
    printf("  delete <文件名>\n");
    printf("  open <文件名>\n");
    printf("  close <文件名>\n");
    printf("  read <文件名>\n");
    printf("  write <文件名> <内容>\n");
    printf("  chmod <文件名> <权限:r|w|rw>\n");
    printf("  disk\n");
    printf("  exit\n");
}

void commandLoop(void) {
    char input[MAX_INPUT];

    while (true) {
        if (currentUser == -1) {
            printf("fs> ");
        } else {
            printf("fs:%s> ", users[currentUser].username);
        }

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        // 去掉 fgets 读入的换行符。
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0) {
            continue;
        }

        char *command = strtok(input, " ");
        
        //处理空格
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "help") == 0) {
            showHelp();
        } 
        else if (strcmp(command, "useradd") == 0) {
            char *username = strtok(NULL, " ");
            char *password = strtok(NULL, " ");

            if (username == NULL || password == NULL) {
                printf("用法：useradd <用户名> <密码>\n");
            } 
            else {
                userAdd(username, password);
            }
        } 
        else if (strcmp(command, "login") == 0) {
            char *username = strtok(NULL, " ");
            char *password = strtok(NULL, " ");

            if (username == NULL || password == NULL) {
                printf("用法：login <用户名> <密码>\n");
            } 
            else {
                login(username, password);
            }
        } 
        else if (strcmp(command, "logout") == 0) {
            logout();
        } 
        else if (strcmp(command, "dir") == 0) {
            listFiles();
        } 
        else if (strcmp(command, "create") == 0) {
            char *filename = strtok(NULL, " ");
            char *lengthText = strtok(NULL, " ");
            char *permission = strtok(NULL, " ");

            if (filename == NULL || lengthText == NULL || permission == NULL) {
                printf("用法：create <文件名> <最大长度> <权限>\n");
            } 
            else {
                createFile(filename, atoi(lengthText), permission);
            }
        } 
        else if (strcmp(command, "delete") == 0) {
            char *filename = strtok(NULL, " ");

            if (filename == NULL) {
                printf("用法：delete <文件名>\n");
            } 
            else {
                deleteFile(filename);
            }
        } 
        else if (strcmp(command, "open") == 0) {
            char *filename = strtok(NULL, " ");

            if (filename == NULL) {
                printf("用法：open <文件名>\n");
            } 
            else {
                openFile(filename);
            }
        } 
        else if (strcmp(command, "close") == 0) {
            char *filename = strtok(NULL, " ");

            if (filename == NULL) {
                printf("用法：close <文件名>\n");
            } 
            else {
                closeFile(filename);
            }
        } 
        else if (strcmp(command, "read") == 0) {
            char *filename = strtok(NULL, " ");

            if (filename == NULL) {
                printf("用法：read <文件名>\n");
            } 
            else {
                readFile(filename);
            }
        } 
        else if (strcmp(command, "write") == 0) {
            char *filename = strtok(NULL, " ");
            /* 第二个参数传空字符串，表示取出剩余整行内容。 */
            char *content = strtok(NULL, "");

            if (filename == NULL || content == NULL) {
                printf("用法：write <文件名> <内容>\n");
            } 
            else {
                writeFile(filename, content);
            }
        } 
        else if (strcmp(command, "chmod") == 0) {
            char *filename = strtok(NULL, " ");
            char *permission = strtok(NULL, " ");

            if (filename == NULL || permission == NULL) {
                printf("用法：chmod <文件名> <权限>\n");
            } 
            else {
                changePermission(filename, permission);
            }
        } 
        else if (strcmp(command, "disk") == 0) {
            showDisk();
        } 
        else if (strcmp(command, "exit") == 0) {
            printf("退出文件系统。\n");
            break;
        } 
        else {
            printf("未知命令：%s。输入 help 查看帮助。\n", command);
        }
    }
}