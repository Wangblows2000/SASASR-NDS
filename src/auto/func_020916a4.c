/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120454[];

s32 func_020916a4(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)data_02120454 + 0x4);
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)(t0 + 0x88) = p0;
    *(u32 *)(*(u32 *)((u8 *)data_02120454 + 0x4) + 0x8c) = p1;
    return 1;
}

#pragma thumb reset
