/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e006c[];
s32 func_02031f90();
s32 func_0200c734();

void func_020214b0(u8 *p0) {
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xacc) != 0) {
        s32 t0 = func_02031f90();
        if (t0 == 0) {
            func_0200c734();
        }
    }
}

#pragma thumb reset
