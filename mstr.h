#ifndef MSTR_H
#define MSTR_H

#include<stddef.h>

size_t stringLen(const char *s);
void *my_memcpy(void *res, const void *str, size_t len);
char *entStr(const char *prompt);
char *strCpy(const char *str);
char *my_strrchr(const char *str, const char ch);
char *my_strchr(const char *str, const char ch);
char *my_strtok(char *str, const char *del);

#endif
