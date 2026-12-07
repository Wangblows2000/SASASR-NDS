/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021151c4[];
s32 func_0203c2a8();

void func_020551e4(s32 p0, u8 *p1) {
    s32 v0 = 0;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) != 0) {
        v0 = 0x1f;
    }
    func_0203c2a8(*(u32 *)data_021151c4, 0x7fff, ((u32)(v0 << 0x18) >> 0x18), 0x2000);
    *(u8 *)((u8 *)*(u32 *)data_021151c4 + 0x12) = 1;
}

#pragma thumb reset
