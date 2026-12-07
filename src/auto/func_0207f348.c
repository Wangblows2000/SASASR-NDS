/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208b97c();
extern u8 data_021202b0[];
s32 func_0208e3c8();

void func_0207f348(s32 p0) {
    s32 t0 = func_0208b97c();
    if (t0 != 0) {
        *(u8 *)((u8 *)*(u32 *)data_021202b0 + 0x1e2a1) = 1;
        func_0208e3c8(0, p0, 1);
    }
}

#pragma thumb reset
