/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210904c[];
s32 func_020d680c();

void func_020558dc(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        if (*(u8 *)t0 != 0) {
            func_020d680c(*(u32 *)p1, data_0210904c, t0);
        }
    }
}

#pragma thumb reset
