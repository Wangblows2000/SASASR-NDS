/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CTRDGi_IsBitIDAtInit(s32 p0) {
    s32 t0 = *(u16 *)0x2fffc30;
    s32 v1 = 0;
    if (t0 != 0xffff) {
        s32 v2 = v1;
        if (t0 != 0) {
            s32 v3 = v2;
            if (((s32)p0 & ~*(u8 *)0x2fffc30) != 0) {
                v3 = 1;
            }
            v2 = v3;
        }
        v1 = v2;
    }
    return v1;
}

#pragma thumb reset
