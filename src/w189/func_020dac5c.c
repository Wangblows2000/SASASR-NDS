#include <nitro/types.h>

#pragma thumb on
char *func_020dac5c(char *dst, const char *src)
{
    char *d = dst;
    while (*src != 0) {
        *dst++ = *src++;
    }
    *dst = 0;
    return d;
}
#pragma thumb reset
