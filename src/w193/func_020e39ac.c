#include <nitro/types.h>

#pragma thumb on

u32 func_020e39ac(const char *s, const char *set) {
    u8 map[32];
    const u8 *p;
    int c;
    u8 *m;
    u32 i;

    m = map;
    i = 32;
    do {
        *m++ = 0;
    } while (--i);
    p = (const u8 *)set;
    while ((c = *p++) != 0) {
        map[(u8)c >> 3] |= (u8)(1 << (c & 7));
    }
    p = (const u8 *)s;
    while ((c = *p++) != 0) {
        if (map[(u8)c >> 3] & (u8)(1 << (c & 7))) {
            break;
        }
    }
    return p - (const u8 *)s - 1;
}

#pragma thumb reset
