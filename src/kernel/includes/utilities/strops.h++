#pragma once

#include "types.h++"

// credit: JDH's Tetris OS bare-metal ring-zero kernel
//
// Some parts may be under the fullowing license:
// https://github.com/Prankiman/tetrisOS/blob/master/LICENSE

char *itoa(int32_t value, char *str, u32 base);

int8_t strncmp(const char *str1, const char *str2, size_t n);
size_t strlen(const char *str);
size_t strlcat(char *dst, const char *src, size_t size);
size_t strlcpy(char *dst, const char *src, size_t n);
const char *strchr(const char *str, char chr);
void strswap(char *str, char char1, char char2);
u32 strcount(char *str, char char1);

/* Append SRC onto DEST.  */
char *strcat(char *dest, const char *src);

/* Append no more than N characters from SRC onto DEST.  */
char *strncat(char *dest, const char *src, size_t n);
