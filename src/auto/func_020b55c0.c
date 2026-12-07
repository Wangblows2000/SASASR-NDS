/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121b7c[];
s32 func_020b55f0();

void func_020b55c0(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = *(s16 *)((u8 *)*(u32 *)((u8 *)data_02121b7c + 0x4) + 0x12da);
    *(u16 *)((u8 *)*(u32 *)((u8 *)data_02121b7c + 0x4) + 0x12da) = 0;
    func_020b55f0(t0, p0, p1, p2, p3);
}

#pragma thumb reset
