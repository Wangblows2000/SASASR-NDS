/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6a0[];
s32 func_020d74f4();

s32 func_020d9810(void) {
    func_020d74f4((*(u32 *)data_0212b6a0 + 0x8), 2);
    return *(u16 *)((u8 *)*(u32 *)data_0212b6a0 + 0x8);
}

#pragma thumb reset
