/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212028c[];

s32 func_0207f194(s32 p0) {
    if (((s32)p0 & ((u32)*(u32 *)((u8 *)data_0212028c + 0x8) >> 4)) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
