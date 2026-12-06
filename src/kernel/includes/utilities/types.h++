#pragma once

// Fixed-width integer types
#ifdef __cplusplus
using int8_t = __INT8_TYPE__;
using uint8_t = __UINT8_TYPE__;

using int16_t = __INT16_TYPE__;
using uint16_t = __UINT16_TYPE__;

using int32_t = __INT32_TYPE__;
using uint32_t = __UINT32_TYPE__;

using int64_t = __INT64_TYPE__;
using uint64_t = __UINT64_TYPE__;

using size_t = __SIZE_TYPE__;

using intptr_t = __INTPTR_TYPE__;
using uintptr_t = __UINTPTR_TYPE__;
#else

// eww ugly syntax
typedef __INT8_TYPE__ int8_t;
typedef __UINT8_TYPE__ uint8_t;

typedef __INT16_TYPE__ int16_t;
typedef __UINT16_TYPE__ uint16_t;

typedef __INT32_TYPE__ int32_t;
typedef __UINT32_TYPE__ uint32_t;

typedef __INT64_TYPE__ int64_t;
typedef __UINT64_TYPE__ uint64_t;

typedef __SIZE_TYPE__ size_t;

typedef __INTPTR_TYPE__ intptr_t;
typedef __UINTPTR_TYPE__ uintptr_t;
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

// nest level 0
#ifdef __cplusplus
#define kStaticAssert(condition) static_assert(condition)

#else

// nest level 1
#ifdef __STDC_VERSION__

// nest level 2
#if __STDC_VERSION__ >= 202311L
#define kStaticAssert(condition) static_assert(condition)
#elif __STDC_VERSION__ >= 201112L
#define kStaticAssert(condition) _Static_assert(condition)
#else
#define kStaticAssert(condition)
#endif

#else // NO __STDC_VERSION__
#define kStaticAssert(condition)
#endif

#endif

#if defined(__x86_64__) || defined(__aarch64__)
kStaticAssert(sizeof(size_t) == sizeof(uint64_t));
#elif defined(__i386__) || defined(__arm__)
kStaticAssert(sizeof(size_t) == sizeof(uint32_t));
#endif

kStaticAssert(CHAR_BIT == 8); // fun fact: char isnt technically explicitly defined as 8 bits
                              // so if an architecture is caught with another definition...
                              // idrk what to say to the devs of that one
#undef kStaticAssert

#ifdef __cplusplus
using i8 = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;
>>>>>>> a3a781d (chore: fixed up types and headers to be accurate and not use stdlib)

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
#else

// eww ugly syntax
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#endif
