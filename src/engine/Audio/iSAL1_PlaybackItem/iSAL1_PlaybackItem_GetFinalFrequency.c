/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FX_Mul();

void iSAL1_PlaybackItem_GetFinalFrequency(u8 *p0, u8 *p1) {
    s32 t0 = FX_Mul(*(u32 *)((u8 *)p1 + 0x3c), *(u32 *)((u8 *)p1 + 0x64));
    *(u32 *)p0 = t0;
}

#pragma thumb reset
