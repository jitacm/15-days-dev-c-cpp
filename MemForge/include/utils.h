#ifndef MEMFORGE_UTILS_H
#define MEMFORGE_UTILS_H

#include <stdbool.h>
#include <stddef.h>

bool util_read_line(char *buffer, size_t size);
bool util_parse_int(const char *str, int *out_val);
bool util_parse_size(const char *str, size_t *out_val);
void util_trim_whitespace(char *str);
bool util_is_blank(const char *str);
bool util_prompt_int(const char *prompt, int *out_val);
bool util_prompt_size(const char *prompt, size_t *out_val);
bool util_prompt_string(const char *prompt, char *buffer, size_t size);
bool util_prompt_confirm(const char *prompt);
void util_wait_enter(void);

#endif /* MEMFORGE_UTILS_H */
