/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120228[];

s32 func_0207c3e0(void) {
    s32 t0 = *(u32 *)data_02120228;
    if (t0 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)t0 + 0x19) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
