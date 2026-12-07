/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5174();
s32 func_020434d8();
s32 func_02043520();

void func_02047160(s32 p0, s32 p1, s32 p2) {
    func_020d5174(*(u32 *)((u8 *)p0 + 0x31c8), 0, 0x70);
    func_020d5174(*(u32 *)((u8 *)p0 + 0x31cc), 0, 0x40);
    s32 t0 = func_020434d8(p0, 0, 1);
    *(u8 *)((u8 *)t0 + 0x4) = p1;
    *(u8 *)((u8 *)t0 + 0x5) = p2;
    func_02043520(p0, t0, -1);
}

#pragma thumb reset
