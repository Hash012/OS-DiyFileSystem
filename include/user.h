#ifndef USER_H
#define USER_H

#include <stdbool.h>
#include "common.h"

int findUser(const char *username);
void userAdd(const char *username,const char *password);
void login(const char *username,const char *passsword);
void logout(void);
bool requireLogin(void);

#endif
