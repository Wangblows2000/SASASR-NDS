/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020aede4();

s32 func_020ad1d0(s32 p0, u8 *p1) {
    s32 t0 = func_020aede4();
    s32 v1 = t0;
    if (t0 == 0) {
        *(u32 *)((u8 *)*(u32 *)p1 + 0xc) = 2;
        *(u32 *)((u8 *)*(u32 *)p1 + 0x10) = 0;
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
