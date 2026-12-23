/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 GXi_DmaId[];
s32 MI_WaitDma();
extern u8 sTexLoad_gx_load3d[];
s32 GX_SetBankForTex();

void GX_EndLoadTex(void) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        MI_WaitDma(t0, -1);
    }
    GX_SetBankForTex(*(u32 *)((u8 *)sTexLoad_gx_load3d + 0x14));
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x1c) = 0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x18) = 0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x4) = 0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x14) = 0;
}

#pragma thumb reset
