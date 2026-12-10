#include <utilities/types.h++>

uint8_t *memset_pattern(void *ptr, const void *pattern, size_t pattern_size, size_t num)
{
    uint8_t *p = reinterpret_cast<uint8_t *>(ptr);
    const uint8_t *pat = reinterpret_cast<const uint8_t *>(pattern);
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
    uint8_t *p = reinterpret_cast<uint8_t *>(ptr);
    while (num--)
    {
        *p++ = (uint8_t)value;
    }
    return ptr;
}

extern "C" void *memcpy(void *dest, const void *src, size_t n)
{
    uint8_t *d = reinterpret_cast<uint8_t *>(dest);
    const uint8_t *s = reinterpret_cast<const uint8_t *>(src);
    while (n--)
    {
        *d++ = *s++;
    }
    return dest;
}

int8_t memcmp(const void *ptr1, const void *ptr2, size_t n)
{
    const uint8_t *s1 = reinterpret_cast<const uint8_t *>(ptr1);
    const uint8_t *s2 = reinterpret_cast<const uint8_t *>(ptr2);

    for (size_t i = 0; i < n; i++)
    {
        if (s1[i] != s2[i])
        {
            return (int8_t)(s1[i] - s2[i]);
        }
    }
    return 0;
}

void *memmove(void *dst, const void *src, size_t n)
{
    uint8_t *d = reinterpret_cast<uint8_t *>(dst);
    const uint8_t *s = reinterpret_cast<const uint8_t *>(src);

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

int8_t memcmp_const(const void *ptr1, const uint8_t val, size_t n)
{
    const uint8_t *s1 = reinterpret_cast<const uint8_t *>(ptr1);

    for (size_t i = 0; i < n; i++)
    {
        if (s1[i] != val)
        {
            return static_cast<uint8_t>(s1[i] - val);
        }
    }
    return 0;
}
