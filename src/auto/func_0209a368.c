/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d5c[];

s32 func_0209a368(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)data_02120d5c;
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x700) = p0;
    *(u32 *)((u8 *)*(u32 *)data_02120d5c + 0x710) = p1;
    return 1;
}

#pragma thumb reset
