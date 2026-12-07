/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020434d8();
s32 func_020d5208();
s32 func_02043520();

void func_02043bb0(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 v0 = 0xe;
    if ((s32)p2 == 0) {
        v0 = 0xd;
    }
    s32 t1 = func_020434d8(p0, v0, ((u32)*(u32 *)p1 >> 0x10));
    func_020d5208(p1, (t1 + 0x4), ((u32)*(u32 *)p1 >> 0x10));
    func_02043520(p0, t1, p3);
}

#pragma thumb reset
