#pragma once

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
