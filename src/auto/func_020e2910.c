/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e1294();

s32 func_020e2910(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
    s32 v2 = (s32)p2;
    if ((u32)(*(u32 *)((u8 *)p0 + 0x8) + (s32)p2) > (u32)t0) {
        v2 = (t0 - t1);
    }
    func_020e1294((*(u32 *)p0 + t1), p1, v2, t1);
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + v2);
    return 1;
}

#pragma thumb reset
