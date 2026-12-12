#pragma once

#include "types.h++"

extern "C" void *memset(void *ptr, int value, size_t num);
extern "C" void *memcpy(void *dest, const void *src, size_t n);
i8 memcmp(const char *str1, const char *str2, size_t n);
void *memmove(void *dst, const void *src, size_t n);

void *memset_pattern(void *ptr, const void *pattern, size_t pattern_size, size_t num);
i8 memcmp_const(const void *ptr1, const u8 val, size_t n);
