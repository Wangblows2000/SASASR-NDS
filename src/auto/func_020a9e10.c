/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e3870();

s32 func_020a9e10(s32 p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x10);
    if (t0 != 0) {
        s32 t1 = func_020e3870(*(u32 *)p2, *(u32 *)t0);
        if (t1 == 0) {
            s32 t2 = func_020e3870(*(u32 *)((u8 *)p2 + 0x4), *(u32 *)((u8 *)t0 + 0x8));
            if (t2 == 0) {
                *(u32 *)*(u32 *)((u8 *)p2 + 0x8) = (u32)p1;
                *(u32 *)((u8 *)p2 + 0xc) = 1;
                return 0;
            }
        }
    }
    return 1;
}

#pragma thumb reset
