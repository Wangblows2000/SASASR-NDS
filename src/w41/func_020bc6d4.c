#include <nitro/types.h>

#pragma thumb on

u32 func_020bc6ac(u8 *s, u8 **end);

BOOL func_020bc6d4(u8 *s, u32 *out) {
    u8 *e;
    u32 ip = 0;
    s32 i;
    u32 v;
    for (i = 0; i < 4; i++) {
        ip <<= 8;
        v = func_020bc6ac(s, &e);
        if (s == e) return FALSE;
        s = e;
        if (v > 0xff || (i != 3 && *s++ != '.') || (i == 3 && *s != 0)) return FALSE;
        ip |= v;
    }
    *out = ip;
    return TRUE;
}

#pragma thumb reset
