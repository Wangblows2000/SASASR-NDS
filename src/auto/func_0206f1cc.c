/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf5c[];

s32 func_0206f1cc(s32 p0) {
    if ((1 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)data_0211bf5c + 0xc);
    }
    if ((2 & (s32)p0) != 0) {
        return *(u32 *)data_0211bf5c;
    }
    if ((4 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)data_0211bf5c + 0x4);
    }
    if ((8 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)data_0211bf5c + 0x8);
    }
    if (((s32)p0 & 0x10) != 0) {
        return *(u32 *)((u8 *)data_0211bf5c + 0x10);
    }
    return 0;
}

#pragma thumb reset
