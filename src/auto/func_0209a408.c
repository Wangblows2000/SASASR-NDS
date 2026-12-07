/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210eee4[];
s32 func_020e3818();

void func_0209a408(u8 *p0, s32 p1, s32 p2) {
    func_020e3818(((u8 *)p0 + 0x6), data_0210eee4, 2);
    *(u16 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)p0 = p2;
}

#pragma thumb reset
