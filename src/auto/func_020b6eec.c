/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121bd0[];

s32 func_020b6eec(void) {
    s32 t0 = (2 | *(u32 *)((u8 *)data_02121bd0 + 0x8));
    *(u32 *)((u8 *)data_02121bd0 + 0x8) = t0;
    return t0;
}

#pragma thumb reset
