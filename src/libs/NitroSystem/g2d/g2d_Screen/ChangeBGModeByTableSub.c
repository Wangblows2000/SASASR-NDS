/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GXS_SetGraphicsMode();

void ChangeBGModeByTableSub(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + (7 & *(volatile u32 *)0x4001000));
    s32 v1 = t0;
    if (t0 >= 8) {
        v1 = (v1 - 0x8);
    }
    GXS_SetGraphicsMode(v1);
}

#pragma thumb reset
