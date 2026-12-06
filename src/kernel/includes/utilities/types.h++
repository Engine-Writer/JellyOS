#pragma once

// C-Compatible Header File
// Fixed-width integer types
typedef signed char int8_t;
typedef unsigned char uint8_t;

typedef signed short int16_t;
typedef unsigned short uint16_t;

typedef signed int int32_t;
typedef unsigned int uint32_t;

typedef __INT64_TYPE__ int64_t;
typedef __UINT64_TYPE__ uint64_t;

typedef __SIZE_TYPE__ size_t;

// Pointer-sized integer types
#if defined(__x86_64__) || defined(_M_X64)
typedef int64_t intptr_t;
typedef uint64_t uintptr_t;
#else
typedef int32_t intptr_t;
typedef uint32_t uintptr_t;
#endif

// Limits
#ifndef INT16_MIN
#define INT16_MIN (-32768)
#endif
#ifndef INT16_MAX
#define INT16_MAX 32767
#endif
#ifndef UINT16_MAX
#define UINT16_MAX 65535
#endif

#ifndef INT32_MIN
#define INT32_MIN (-2147483647 - 1)
#endif
#ifndef INT32_MAX
#define INT32_MAX 2147483647
#endif
#ifndef UINT32_MAX
#define UINT32_MAX 4294967295U
#endif

#ifndef INT64_MIN
#define INT64_MIN (-9223372036854775807LL - 1)
#endif
#ifndef INT64_MAX
#define INT64_MAX 9223372036854775807LL
#endif
#ifndef UINT64_MAX
#define UINT64_MAX 18446744073709551615ULL
#endif

#ifndef SIZE_MAX
#define SIZE_MAX __SIZE_MAX__
#endif

#ifndef CHAR_BIT
#define CHAR_BIT __CHAR_BIT__
#endif

#ifdef __cplusplus
#define kStaticAssert(condition) static_assert(condition)
#else
#ifdef __STDC_VERSION__
#if __STDC_VERSION__ >= 202311L
#define kStaticAssert(condition) static_assert(condition)
#elif __STDC_VERSION__ >= 201112L
#define kStaticAssert(condition) _Static_assert(condition)
#else
#define kStaticAssert(condition)
#endif
#else
#define kStaticAssert(condition)
#endif
#endif

kStaticAssert(sizeof(size_t) == sizeof(uint64_t) || sizeof(size_t) == sizeof(uint32_t));
kStaticAssert(CHAR_BIT == 8);

#undef kStaticAssert
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

// uhh idk where to put this lmao
#define CONCAT_IMPL(x, y) x##y
#define CONCAT(x, y) CONCAT_IMPL(x, y)

#define __MIN_IMPL(_x, _y, _xn, _yn)                                                                                   \
    __extension__({                                                                                                    \
        __typeof__(_x) _xn = (_x);                                                                                     \
        __typeof__(_y) _yn = (_y);                                                                                     \
        (_xn < _yn ? _xn : _yn);                                                                                       \
    })
#define MIN(_x, _y) __MIN_IMPL(_x, _y, CONCAT(__x, __COUNTER__), CONCAT(__y, __COUNTER__))

#define __MAX_IMPL(_x, _y, _xn, _yn)                                                                                   \
    __extension__({                                                                                                    \
        __typeof__(_x) _xn = (_x);                                                                                     \
        __typeof__(_y) _yn = (_y);                                                                                     \
        (_xn > _yn ? _xn : _yn);                                                                                       \
    })
#define MAX(_x, _y) __MAX_IMPL(_x, _y, CONCAT(__x, __COUNTER__), CONCAT(__y, __COUNTER__))

#define CLAMP(_x, _mi, _ma) (MAX(_mi, MIN(_x, _ma)))

// returns the highest set bit of x
// i.e. if x == 0xF, HIBIT(x) == 3 (4th index)
// WARNING: currently only works for up to 32-bit types
#define HIBIT(_x) (31 - __builtin_clz((_x)))

// returns the lowest set bit of x
#define LOBIT(_x)                                                                                                      \
    __extension__({                                                                                                    \
        __typeof__(_x) __x = (_x);                                                                                     \
        HIBIT(__x & -__x);                                                                                             \
    })

// returns _v with _n-th bit = _x
#define BIT_SET(_v, _n, _x)                                                                                            \
    __extension__({                                                                                                    \
        __typeof__(_v) __v = (_v);                                                                                     \
        (__v ^ ((-(_x) ^ __v) & (1 << (_n))));                                                                         \
    })

#define PACKED __attribute__((packed))

#define _STR(x) #x
#define STR(x) _STR(x)

#ifndef volasm
#define volasm asm volatile
#endif

#define CLI() volasm("cli")
#define STI() volasm("sti")
#define HALT() volasm("hlt")
#define INTERRUPT(n) volasm("int %0" : : "N"(n))

#define FLAG_SET(x, flag) x |= (flag)
#define FLAG_UNSET(x, flag) x &= ~(flag)

#define ALIGN_UP(addr, align) (((addr) + (align) - 1) & ~((align) - 1))
#define ALIGN_DOWN(addr, align) ((addr) & ~((align) - 1))

#define unlikely(x) __builtin_expect(!!(x), 0)
#define likely(x) __builtin_expect(!!(x), 1)
