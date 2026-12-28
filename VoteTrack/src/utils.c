#include "utils.h"
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int readText(const char *prompt, char *out, size_t capacity) {
    char line[256];
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin))
            return 0;
        // Drain oversized input so it cannot answer a later prompt.
        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
            puts("Input too long.");
            continue;
        }
        char *s = line;
        while (isspace((unsigned char)*s))
            s++;
        size_t n = strlen(s);
        while (n && isspace((unsigned char)s[n - 1]))
            n--;
        s[n] = '\0';
        if (!n || n >= capacity || strpbrk(s, "\t\r\v\f\033")) {
            printf("Enter 1 to %zu bytes of plain text.\n", capacity - 1);
            continue;
        }
        memcpy(out, s, n + 1);
        return 1;
    }
}
// All choices and identifiers are positive. Zero signals end of input.
int number(const char *prompt, int low, int high) {
    char line[64];
    while (readText(prompt, line, sizeof line)) {
        char *end;
        errno = 0;
        long n = strtol(line, &end, 10);
        if (!errno && !*end && n >= low && n <= high)
            return (int)n;
        printf("Enter a whole number from %d to %d.\n", low, high);
    }
    return 0;
}
int confirm(const char *prompt) {
    char answer[8];
    return readText(prompt, answer, sizeof answer) &&
           (!strcmp(answer, "y") || !strcmp(answer, "Y"));
}
