#include <nitro/types.h>
#include "libs/MSL/common/wstring.h"

#pragma thumb on

u32 wcslen(const u16 *s) {
    u32 n = (u32)-1;

    do {
        n++;
    } while (*s++);
    return n;
}

u16 *wcscpy(u16 *dst, const u16 *src) {
    u16 *d = dst;

    while ((*d++ = *src++) != 0) {
    }
    return dst;
}

#pragma thumb reset

