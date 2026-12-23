/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();
extern u8 sFades_util_fade[];
s32 G2x_SetBlendBrightness_();

void DWCUtilFade_Init(void) {
    s32 t0 = DWCUtilHeap_Alloc(0x18, 4);
    *(u32 *)sFades_util_fade = t0;
    G2x_SetBlendBrightness_(0x4000050, 0x3f, 0x10);
    G2x_SetBlendBrightness_(0x4001050, 0x3f, 0x10);
}

#pragma thumb reset
