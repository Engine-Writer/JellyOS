#pragma once

#include "types.h++"

// credit: JDH's Tetris OS bare-metal ring-zero kernel
//
// Some parts may be under the fullowing license:
// https://github.com/Prankiman/tetrisOS/blob/master/LICENSE

char *itoa(int32_t value, char *str, uint32_t base);

#define strncmp __builtin_strncmp
#define strlen __builtin_strlen

size_t strlcat(char *dst, const char *src, size_t size);
size_t strlcpy(char *dst, const char *src, size_t n);
const char *strchr(const char *str, char chr);
void strswap(char *str, char char1, char char2);
uint32_t strcount(char *str, char char1);

/* Append SRC onto DEST.  */
char *strcat(char *dest, const char *src);

/* Append no more than N characters from SRC onto DEST.  */
char *strncat(char *dest, const char *src, size_t n);
