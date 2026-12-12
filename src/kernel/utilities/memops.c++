#include <utilities/types.h++>

u8 *memset_pattern(void *ptr, const void *pattern, size_t pattern_size, size_t num)
{
    u8 *p = reinterpret_cast<u8 *>(ptr);
    const u8 *pat = reinterpret_cast<const u8 *>(pattern);
    size_t pat_idx = 0;

    for (size_t i = 0; i < num; i++)
    {
        p[i] = pat[pat_idx];
        pat_idx = (pat_idx + 1) % pattern_size;
    }

    return p;
}

extern "C" void *memset(void *ptr, int value, size_t num)
{
    u8 *p = reinterpret_cast<u8 *>(ptr);
    while (num--)
    {
        *p++ = static_cast<u8>(value);
    }
    return ptr;
}

extern "C" void *memcpy(void *dest, const void *src, size_t n)
{
    u8 *d = reinterpret_cast<u8 *>(dest);
    const u8 *s = reinterpret_cast<const u8 *>(src);
    while (n--)
    {
        *d++ = *s++;
    }
    return dest;
}

i8 memcmp(const void *ptr1, const void *ptr2, size_t n)
{
    const u8 *s1 = reinterpret_cast<const u8 *>(ptr1);
    const u8 *s2 = reinterpret_cast<const u8 *>(ptr2);

    for (size_t i = 0; i < n; i++)
    {
        if (s1[i] != s2[i])
        {
            return static_cast<i8>(s1[i] - s2[i]);
        }
    }
    return 0;
}

void *memmove(void *dst, const void *src, size_t n)
{
    u8 *d = reinterpret_cast<u8 *>(dst);
    const u8 *s = reinterpret_cast<const u8 *>(src);

    if (d < s)
    {
        return memcpy(dst, src, n);
    }

    for (size_t i = n; i > 0; i--)
    {
        d[i - 1] = s[i - 1];
    }

    return dst;
}

i8 memcmp_const(const void *ptr1, const u8 val, size_t n)
{
    const u8 *s1 = reinterpret_cast<const u8 *>(ptr1);

    for (size_t i = 0; i < n; i++)
    {
        if (s1[i] != val)
        {
            return static_cast<i8>(s1[i] - val);
        }
    }
    return 0;
}
