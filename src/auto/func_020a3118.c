/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020a6fd0();
s32 func_020a3a3c();

void func_020a3118(u8 *p0) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)p0;
        if (t0 != 0) {
            if (*(u32 *)((u8 *)t0 + 0x108) == 0) {
                func_020a6fd0(p0, 1, t0);
                func_020a3a3c(p0);
            }
        }
    }
}

#pragma thumb reset
