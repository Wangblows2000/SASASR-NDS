/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ddcb0();
extern u8 data_02117860[];

void func_0204890c(s32 p0, s32 p1) {
    if ((s32)p1 == 1) {
        func_020ddcb0();
        *(u32 *)data_02117860 = 2;
        s32 t0 = *(u32 *)((u8 *)data_02117860 + 0x4);
        if (t0 != 0) {
            ((s32 (*)())t0)(0, t0);
        }
    }
}

#pragma thumb reset
