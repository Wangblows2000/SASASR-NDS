/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd00[];
s32 func_020743bc();

void func_02073e70(s32 p0, s32 p1, s32 p2) {
    func_020743bc((*(u32 *)((u8 *)data_0211dd00 + 0x8) + ((s32)p1 << 8)), ((s32)p2 << 8), p0, *(u32 *)((u8 *)data_0211dd00 + 0x8));
}

#pragma thumb reset
