#include <nitro/types.h>

#pragma thumb on

extern u16 pairlist[];
BOOL has_method(u8 *p, s32 n, s32 w, u32 id);

u16 select_method(u8 *p, s32 n, s32 w) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (has_method(p, n, w, pairlist[i])) return pairlist[i];
    }
    return 0;
}

#pragma thumb reset
