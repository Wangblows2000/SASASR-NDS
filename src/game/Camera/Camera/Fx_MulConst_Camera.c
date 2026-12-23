/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FX_Mul();

void Fx_MulConst_Camera(u8 *p0, u8 *p1, u8 *p2) {
    s32 t0 = FX_Mul(*(u32 *)p1, *(u32 *)p2);
    *(u32 *)p0 = t0;
}

#pragma thumb reset
