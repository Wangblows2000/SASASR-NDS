#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Renderer.h"
#include "libs/NitroSystem/g2d/g2d_RendererCore.h"

#pragma thumb on

void NNS_G2dSetRendererFlipMode(UnkStruct_020c4340 *o, BOOL a, BOOL b) {
    NNS_G2dSetRndCoreFlipMode(o, a, b);
}

void NNS_G2dSetRendererPaletteTbl(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x78) = p1;
}

s32 NNS_G2dGetRendererPaletteTbl(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x78);
}

void NNS_G2dResetRendererPaletteTbl(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x78) = 0;
}

void NNS_G2dSetRendererImageProxy(u8 *p0, s32 p1, s32 p2) {
    NNS_G2dSetRndCoreImageProxy(p0, p1, p2);
}

#pragma thumb reset

