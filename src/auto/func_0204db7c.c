/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0204b1a8();
s32 func_0206c68c();

void func_0204db7c(s32 p0, u8 *p1) {
    s32 t0 = func_0204b1a8(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    func_0206c68c(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
