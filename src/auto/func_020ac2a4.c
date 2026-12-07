/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021115a0[];

s32 func_020ac2a4(void) {
    if (*(u32 *)((u8 *)data_021115a0 + 0x4) != -1) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
