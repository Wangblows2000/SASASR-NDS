#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Renderer.h"
#include "libs/NitroSystem/g2d/g2d_RendererCore.h"

#pragma thumb on

void NNS_G2dSetRendererFlipMode(void) {
    ((s32 (*)())NNS_G2dSetRndCoreFlipMode)();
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

void NNS_G2dSetRendererImageProxy(void) {
    ((s32 (*)())NNS_G2dSetRndCoreImageProxy)();
}

#pragma thumb reset

