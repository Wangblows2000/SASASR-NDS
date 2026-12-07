/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e0cf8();

void func_020a1294(u8 *p0) {
    s32 t0 = *(u32 *)*(u32 *)p0;
    if (t0 != 0) {
        if (t0 == 1) {
            s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
            if (t1 != 0) {
                func_020e0cf8(t1);
            }
            *(u32 *)((u8 *)p0 + 0x8) = 0;
        }
    }
}

#pragma thumb reset
