/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206b1d0();
s32 func_0206c26c();
extern u8 data_0210bf38[];
s32 func_0206ca1c();
extern u8 data_0210afd8[];
s32 func_0206c5a0();

void func_0206b210(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_0206b1d0(p2);
    s32 t1 = func_0206c26c(p1);
    s32 t2 = func_0206b1d0(p3);
    func_0206ca1c(p0, data_0210bf38, t0, *(u32 *)((u8 *)t1 + 0xc), t2);
    func_0206c5a0(p0, data_0210afd8);
}

#pragma thumb reset
