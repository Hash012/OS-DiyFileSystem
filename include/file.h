#ifndef FILE_H
#define FILE_H

#include <stdbool.h>
#include "common.h"

iNode *findFile(const char *filename);
bool isValidPermission(const char *permission);
bool canRead(const char *permission);
bool canWrite(const char *permission);
void createFile(const char *filename,int maxLength,const char *permission);
void listFiles(void);
void openFile(const char *filename);
void closeFile(const char *filename);
void writeFile(const char *filename, const char *content);
void readFile(const char *filename);
void deleteFile(const char *filename);
void changePermission(const char *filename, const char *permission);


#endif