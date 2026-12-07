/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114d7c[];
s32 func_0202072c();
s32 func_0201fa44();
s32 func_0201fa5c();
s32 func_0201f728();
s32 func_0206c68c();

void func_0204d958(s32 p0, s32 p1) {
    s32 t0 = func_0202072c(*(u32 *)data_02114d7c);
    s32 t1 = func_0201fa44();
    s32 t2 = func_0201fa5c(t0, 0);
    s32 t3 = func_0201f728(t1, t2);
    func_0206c68c(((u8 *)p1 + 0x14), t3);
}

#pragma thumb reset
