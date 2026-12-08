#include <nitro/types.h>

#pragma thumb on

u32 func_02091b38(const u8 *p, s32 n) {
    u32 mask = 0;
    s32 i;
    for (i = 0; i < n; i++) {
        mask |= 1 << p[i];
    }
    return mask;
}

#pragma thumb reset
