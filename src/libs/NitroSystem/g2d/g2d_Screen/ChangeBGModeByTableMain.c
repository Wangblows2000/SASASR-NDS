/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_SetGraphicsMode();

void ChangeBGModeByTableMain(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + (7 & *(volatile u32 *)0x4000000));
    s32 v1 = 8;
    if ((8 & *(volatile u32 *)0x4000000) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    s32 v2 = 1;
    if (v1 == 0) {
        v2 = 0;
    }
    s32 v3 = t0;
    if (t0 >= 8) {
        v3 = (v3 - 0x8);
    }
    GX_SetGraphicsMode(1, v3, v2);
}

#pragma thumb reset
