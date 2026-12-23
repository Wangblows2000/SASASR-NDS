#include <nitro/types.h>

#pragma thumb on

u16 *wcscpy(u16 *dst, const u16 *src) {
    u16 *d = dst;

    while ((*d++ = *src++) != 0) {
    }
    return dst;
}

#pragma thumb reset
