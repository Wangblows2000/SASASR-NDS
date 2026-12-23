/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G3dGlbInit();
s32 FX_Mul();
extern u8 gDisplay[];
s32 Display_UpdateProjection();

void FrontEndModel_ResetRenderState(s32 p0) {
    NNS_G3dGlbInit();
    s32 t0 = FX_Mul(0x14000, 0x47);
    s32 t1 = *(u32 *)gDisplay;
    *(u32 *)((u8 *)t1 + 0x8) = t0;
    Display_UpdateProjection(t1, t1);
    *(u32 *)((u8 *)p0 + 0xbc) = 0;
}

#pragma thumb reset
