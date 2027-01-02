#include "utils.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool pl_read_line(char *buf, size_t size) {
    if (buf == NULL || size == 0) {
        return false;
    }
    if (fgets(buf, (int)size, stdin) == NULL) {
        return false;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    pl_trim(buf);
    return true;
}

void pl_trim(char *str) {
    if (str == NULL) {
        return;
    }
    char *start = str;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    if (start != str) {
        memmove(str, start, strlen(start) + 1U);
    }
    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[len - 1] = '\0';
        len--;
    }
}

bool pl_parse_int(const char *str, int *out_val) {
    if (str == NULL || out_val == NULL || str[0] == '\0') {
        return false;
    }
    char *endptr = NULL;
    errno = 0;
    long val = strtol(str, &endptr, 10);
    if (errno == ERANGE || endptr == str) {
        return false;
    }
    while (*endptr != '\0') {
        if (!isspace((unsigned char)*endptr)) {
            return false;
        }
        endptr++;
    }
    if (val < INT_MIN || val > INT_MAX) {
        return false;
    }
    *out_val = (int)val;
    return true;
}

bool pl_prompt_int(const char *prompt, int *out_val) {
    char buf[128];
    printf("%s", prompt);
    if (!pl_read_line(buf, sizeof(buf))) {
        return false;
    }
    return pl_parse_int(buf, out_val);
}

bool pl_prompt_string(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    if (!pl_read_line(buf, size)) {
        return false;
    }
    return buf[0] != '\0';
}

bool pl_prompt_confirm(const char *prompt) {
    char buf[32];
    printf("%s (y/n): ", prompt);
    if (!pl_read_line(buf, sizeof(buf))) {
        return false;
    }
    return (buf[0] == 'y' || buf[0] == 'Y') && buf[1] == '\0';
}

bool pl_file_exists(const char *path) {
    if (path == NULL || path[0] == '\0') {
        return false;
    }
    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        return false;
    }
    fclose(fp);
    return true;
}

bool pl_paths_equal(const char *a, const char *b) {
    if (a == NULL || b == NULL) {
        return false;
    }
    while (*a != '\0' && *b != '\0') {
        char ca = (*a == '\\') ? '/' : (char)tolower((unsigned char)*a);
        char cb = (*b == '\\') ? '/' : (char)tolower((unsigned char)*b);
        if (ca != cb) {
            return false;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

void pl_wait_enter(void) {
    char buf[32];
    printf("\nPress Enter to return to the main menu...");
    if (fgets(buf, (int)sizeof(buf), stdin) == NULL) {
        return;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
}
