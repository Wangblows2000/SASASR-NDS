/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021295f0[];

s32 func_020d4490(void) {
    return *(u16 *)((u8 *)*(u32 *)((u8 *)data_021295f0 + 0xc) + 0xc);
}

#pragma thumb reset
