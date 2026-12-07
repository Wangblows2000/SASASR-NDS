/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b8780();

s32 func_020b7378(s32 p0, u8 *p1, s32 p2) {
    s32 v0 = (s32)p0;
    if ((s32)p2 == 0) {
        v0 = 0;
    }
    *(u32 *)((u8 *)p1 + 0x4) = v0;
    *(u32 *)p1 = p2;
    s32 t1 = func_020b8780(p2);
    return ((s32)p0 + t1);
}

#pragma thumb reset
