#include "utils.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool util_read_line(char *buffer, size_t size) {
    if (buffer == NULL || size == 0) {
        return false;
    }

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return false;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    util_trim_whitespace(buffer);
    return true;
}

void util_trim_whitespace(char *str) {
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

bool util_is_blank(const char *str) {
    if (str == NULL) {
        return true;
    }
    while (*str != '\0') {
        if (!isspace((unsigned char)*str)) {
            return false;
        }
        str++;
    }
    return true;
}

bool util_parse_int(const char *str, int *out_val) {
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

bool util_parse_size(const char *str, size_t *out_val) {
    if (str == NULL || out_val == NULL || str[0] == '\0') {
        return false;
    }

    const char *p = str;
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '\0' || *p == '-') {
        return false;
    }

    char *endptr = NULL;
    errno = 0;
    unsigned long val = strtoul(p, &endptr, 10);
    if (errno == ERANGE || endptr == p) {
        return false;
    }
    while (*endptr != '\0') {
        if (!isspace((unsigned char)*endptr)) {
            return false;
        }
        endptr++;
    }
    #if SIZE_MAX < ULONG_MAX
    if (val > (unsigned long)SIZE_MAX) {
        return false;
    }
#endif
    *out_val = (size_t)val;
    return true;
}

bool util_prompt_int(const char *prompt, int *out_val) {
    char buf[128];
    printf("%s", prompt);
    if (!util_read_line(buf, sizeof(buf))) {
        return false;
    }
    return util_parse_int(buf, out_val);
}

bool util_prompt_size(const char *prompt, size_t *out_val) {
    char buf[128];
    printf("%s", prompt);
    if (!util_read_line(buf, sizeof(buf))) {
        return false;
    }
    return util_parse_size(buf, out_val);
}

bool util_prompt_string(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (!util_read_line(buffer, size)) {
        return false;
    }
    return !util_is_blank(buffer);
}

bool util_prompt_confirm(const char *prompt) {
    char buf[32];
    printf("%s (y/n): ", prompt);
    if (!util_read_line(buf, sizeof(buf))) {
        return false;
    }
    return (buf[0] == 'y' || buf[0] == 'Y') && buf[1] == '\0';
}

void util_wait_enter(void) {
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
