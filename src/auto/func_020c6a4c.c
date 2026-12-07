/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c6b74();
s32 func_020c93f0();
s32 func_020c6c7c();

void func_020c6a4c(s32 p0, s32 p1) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x2c);
        if (t0 != 0) {
            if ((s32)p1 == 0) {
                func_020c6b74(p0, t0, p1);
                return;
            }
            func_020c93f0(((u8 *)p0 + 0x1c), 0);
            func_020c6c7c(p0, 0);
            *(u8 *)((u8 *)p0 + 0x2c) = 2;
        }
    }
}

#pragma thumb reset
