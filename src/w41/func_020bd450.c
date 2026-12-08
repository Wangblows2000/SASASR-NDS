#include <nitro/types.h>

#pragma thumb on

BOOL func_020bd450(u8 *p, s32 n, s32 w, u32 id) {
    s32 i;
    u32 v;
    for (i = 0; i < n; i++) {
        v = (p[0] << 8) + p[1];
        if (w == 3) v = (v << 8) + p[2];
        if (v == id) return TRUE;
        p += w;
    }
    return FALSE;
}

#pragma thumb reset
