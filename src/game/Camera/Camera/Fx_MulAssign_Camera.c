/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FX_Mul();

s32 Fx_MulAssign_Camera(u8 *p0, u8 *p1) {
    s32 t0 = FX_Mul(*(u32 *)p0, *(u32 *)p1);
    *(u32 *)p0 = t0;
    return (s32)p0;
}

#pragma thumb reset
