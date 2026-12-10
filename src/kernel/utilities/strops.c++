#include <utilities/memops.h++>
#include <utilities/types.h++>

char *itoa(int32_t value, char *str, uint32_t base)
{
    int i = 0;
    int is_negative = 0;

    if (value == 0)
    {
        str[i++] = '0';
        str[i] = '\0';
        return str;
    }

    if (value < 0 && base == 10)
    {
        is_negative = 1;
        value = -value;
    }

    while (value != 0)
    {
        int rem = value % base;
        str[i++] = (rem > 9) ? (rem - 10) + 'a' : rem + '0';
        value = value / base;
    }

    if (is_negative)
    {
        str[i++] = '-';
    }

    str[i] = '\0';

    // Reverse the string to get the correct order
    int start = 0;
    int end = i - 1;
    while (start < end)
    {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }

    return str;
}

int8_t strncmp(const char *str1, const char *str2, size_t n)
{
    while (n-- > 0)
    {
        if (*str1 != *str2)
        {
            return static_cast<uint8_t>(*str1) - static_cast<uint8_t>(*str2);
        }
        if (*str1 == '\0')
        {
            return 0;
        }
        str1++;
        str2++;
    }
    return 0;
}

size_t strlen(const char *str)
{
    size_t l = 0;
    while (*str++ != 0)
    {
        l++;
    }
    return l;
}

// SEE: https://opensource.apple.com/source/Libc/Libc-1158.30.7/string/strlcat.c.auto.html
size_t strlcat(char *dst, const char *src, size_t size)
{
    const size_t sl = strlen(src), dl = strlen(dst);

    if (dl == size)
    {
        return size + sl;
    }

    if (sl < (size - dl))
    {
        memcpy(dst + dl, src, sl + 1);
    }
    else
    {
        memcpy(dst + dl, src, size - dl - 1);
        dst[size - 1] = '\0';
    }

    return sl + dl;
}

size_t strlcpy(char *dst, const char *src, size_t n)
{
    char *d = dst;
    const char *s = src;
    size_t size = n;

    while (--n > 0)
    {
        if ((*d++ = *s++) == 0)
        {
            break;
        }
    }

    if (n == 0)
    {
        if (size != 0)
        {
            *d = 0;
        }
        while (*s++)
            ;
    }

    return s - src - 1;
}

const char *strchr(const char *str, char chr)
{
    if (str == nullptr)
        return nullptr;

    while (*str)
    {
        if (*str == chr)
            return str;

        ++str;
    }

    return nullptr;
}

void strswap(char *str, char char1, char char2)
{
    if (str == nullptr)
        return;

    while (*str)
    {
        if (*str == char1)
        {
            *str = char2;
        }
        ++str;
    }
}

uint32_t strcount(char *str, char char1)
{
    if (str == nullptr)
        return 0;

    uint32_t count = 0;

    while (*str)
    {
        if (*str == char1)
        {
            ++count;
        }
        ++str;
    }
    return count;
}

/* strcat: append src onto dest.  Assumes dest has enough space. */
char *strcat(char *dest, const char *src)
{
    char *d = dest;

    while (*d != '\0')
        d++;
    while ((*d++ = *src++) != '\0')
    {
    }

    return dest;
}

char *strncat(char *dest, const char *src, size_t n)
{
    char *d = dest;

    while (*d != '\0')
        d++;
    while (n-- != 0 && *src != '\0')
    {
        *d++ = *src++;
    }

    *d = '\0';
    return dest;
}
