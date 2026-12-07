/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0204b7a8();
s32 func_0206c650();

void func_020551b8(s32 p0, u8 *p1) {
    s32 t0 = func_0204b7a8(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    s32 v1 = 1;
    if (t0 != 0) {
        v1 = 0;
    }
    func_0206c650(((u8 *)p1 + 0x14), v1);
}

#pragma thumb reset
