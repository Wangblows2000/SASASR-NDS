#include <nitro/types.h>

#pragma thumb on

#define W41_D2(p) ((p)[0] * 10 + (p)[1] - 0x210)

u32 func_020bcbc0(u8 *s, s32 type) {
    u32 y = W41_D2(s);
    s += 2;
    if (type == 0x17) {
        if (y < 50) {
            y += 2000;
        } else {
            y += 1900;
        }
    } else {
        y = y * 100 + W41_D2(s);
        s += 2;
    }
    return (y << 16) + (W41_D2(s) << 8) + W41_D2(s + 2);
}

#pragma thumb reset
