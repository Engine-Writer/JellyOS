#pragma once

#include "types.h++"

extern "C" void *memset(void *ptr, int value, size_t num);
extern "C" void *memcpy(void *dest, const void *src, size_t n);
int8_t memcmp(const char *str1, const char *str2, size_t n);
void *memmove(void *dst, const void *src, size_t n);

void *memset_pattern(void *ptr, const void *pattern, size_t pattern_size, size_t num);
int8_t memcmp_const(const void *ptr1, const uint8_t val, size_t n);
