/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205603c();
s32 func_0205e248();
s32 func_0206c650();

void func_0204bbdc(s32 p0, u8 *p1) {
    func_0205603c(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    s32 t0 = func_0205e248();
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
