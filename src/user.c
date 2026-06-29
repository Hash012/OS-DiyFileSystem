#include <stdio.h>
#include <string.h>
#include "user.h"

int findUser(const char *username){
    for(int i=0;i<userCount;i++){
        if(strcmp(users[i].username,username)==0){
            return i;
        }
    }
    return -1;
}

void userAdd(const char *username,const char *password){
    if(userCount>=MAX_USERS){
        printf("用户数量已满。\n");
        return;
    }

    if (findUser(username) != -1) {
        printf("用户已存在。\n");
        return;
    }

    strcpy(users[userCount].username, username);
    strcpy(users[userCount].password, password);
    users[userCount].files = NULL;
    userCount++;

    printf("用户 %s 创建成功。\n", username);
}

void login(const char *username, const char *password){
    int index = findUser(username);
    if (index == -1) {
        printf("用户不存在。\n");
        return;
    }

    if (strcmp(users[index].password, password) != 0){
        printf("密码错误。\n");
        return;
    }

    currentUser = index;
    printf("用户 %s 登录成功。\n", username);
}


void logout(void) {
    if (currentUser == -1) {
        printf("当前没有用户登录。\n");
        return;
    }
    printf("用户 %s 已退出。\n", users[currentUser].username);
    currentUser = -1;
}


bool requireLogin(void) {
    if (currentUser == -1) {
        printf("请先登录。\n");
        return false;
    }
    return true;
}
