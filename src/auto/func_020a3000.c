/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020a3a00();

void func_020a3000(u8 *p0) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)p0;
        if (t0 != 0) {
            func_020a3a00(p0, t0);
        }
    }
}

#pragma thumb reset
