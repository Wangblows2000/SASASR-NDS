/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 pTheInstance_[];

void NNS_G2dSetRndCoreCurrentMtx2D(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)pTheInstance_;
    *(u32 *)((u8 *)t0 + 0x2c) = p0;
    *(u32 *)((u8 *)t0 + 0x28) = p1;
}

#pragma thumb reset
