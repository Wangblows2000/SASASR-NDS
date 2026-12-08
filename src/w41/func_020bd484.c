#include <nitro/types.h>

#pragma thumb on

extern u16 data_02113774[];
BOOL func_020bd450(u8 *p, s32 n, s32 w, u32 id);

u16 func_020bd484(u8 *p, s32 n, s32 w) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (func_020bd450(p, n, w, data_02113774[i])) return data_02113774[i];
    }
    return 0;
}

#pragma thumb reset
