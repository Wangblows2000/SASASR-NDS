/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cf4c();
extern u8 data_021202b8[];
s32 func_0207f268();
s32 func_0207c928();
s32 func_0208d204();
s32 func_0208d2e4();

void func_0207c864(s32 p0) {
    s32 t0 = func_0208cf4c(0, 0);
    s32 t1 = func_0207f268(*(u32 *)data_021202b8, p0);
    s32 t2 = func_0207c928();
    func_0208d204(t0, 0xd, 0x28, 0xe6, 0x70, 2, t2, t1);
    func_0208d2e4(t0);
}

#pragma thumb reset
