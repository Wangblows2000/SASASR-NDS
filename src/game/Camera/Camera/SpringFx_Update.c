/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FX_Mul();

void SpringFx_Update(u8 *p0, u8 *p1, u8 *p2, u8 *p3) {
    s32 t0 = FX_Mul((*(u32 *)p1 - *(u32 *)p0), *(u32 *)p2);
    s32 t1 = FX_Mul(*(u32 *)((u8 *)p0 + 0x4), (0x1000 - *(u32 *)p2), *(u32 *)p2);
    *(u32 *)((u8 *)p0 + 0x4) = (t1 + t0);
    s32 t2 = FX_Mul((t1 + t0), *(u32 *)p3);
    s32 t3 = *(u32 *)p0;
    *(u32 *)((u8 *)p0 + 0x4) = t2;
    *(u32 *)p0 = (t3 + t2);
}

#pragma thumb reset
