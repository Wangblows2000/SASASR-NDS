/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce1a4();

void func_02010350(u8 *p0, u8 *p1, u8 *p2, u8 *p3) {
    s32 t0 = func_020ce1a4((*(u32 *)p1 - *(u32 *)p0), *(u32 *)p2);
    s32 t1 = func_020ce1a4(*(u32 *)((u8 *)p0 + 0x4), (0x1000 - *(u32 *)p2), *(u32 *)p2);
    *(u32 *)((u8 *)p0 + 0x4) = (t1 + t0);
    s32 t2 = func_020ce1a4((t1 + t0), *(u32 *)p3);
    s32 t3 = *(u32 *)p0;
    *(u32 *)((u8 *)p0 + 0x4) = t2;
    *(u32 *)p0 = (t3 + t2);
}

#pragma thumb reset
