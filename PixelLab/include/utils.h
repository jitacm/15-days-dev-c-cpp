#ifndef PIXELLAB_UTILS_H
#define PIXELLAB_UTILS_H

#include <stdbool.h>
#include <stddef.h>

bool pl_read_line(char *buf, size_t size);
void pl_trim(char *str);
bool pl_parse_int(const char *str, int *out_val);
bool pl_prompt_int(const char *prompt, int *out_val);
bool pl_prompt_string(const char *prompt, char *buf, size_t size);
bool pl_prompt_confirm(const char *prompt);
bool pl_file_exists(const char *path);
bool pl_paths_equal(const char *a, const char *b);
void pl_wait_enter(void);

#endif /* PIXELLAB_UTILS_H */
