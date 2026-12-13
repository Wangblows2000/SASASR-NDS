#include <nitro/types.h>

#pragma thumb on
u32 func_020d8e48(u32 bcd) {
    u32 r = 0;
    u32 m;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (((bcd >> (i * 4)) & 0xf) >= 10) {
            return 0;
        }
    }
    for (i = 0, m = 1; i < 8; i++) {
        r += ((bcd >> (i * 4)) & 0xf) * m;
        m *= 10;
    }
    return r;
}
#pragma thumb reset
