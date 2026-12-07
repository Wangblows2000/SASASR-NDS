/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf5c[];

s32 func_0206f250(void) {
    s32 t0 = *(u32 *)((u8 *)data_0211bf5c + 0xc);
    s32 v1 = t0;
    if (t0 != 0) {
        v1 = *(u8 *)((u8 *)v1 + 0x9);
    } else {
        v1 = 0;
    }
    return ((u32)(v1 << 0x18) >> 0x18);
}

#pragma thumb reset
