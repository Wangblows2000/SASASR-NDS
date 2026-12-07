/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021295f0[];

s32 func_020d44e0(void) {
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)data_021295f0 + 0xc) + 0x50d) == 1) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
