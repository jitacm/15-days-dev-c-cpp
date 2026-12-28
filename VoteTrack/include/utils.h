#ifndef UTILS_H
#define UTILS_H
#include <stddef.h>
int readText(const char *prompt, char *out, size_t capacity);
int number(const char *prompt, int low, int high);
int confirm(const char *prompt);
#endif
