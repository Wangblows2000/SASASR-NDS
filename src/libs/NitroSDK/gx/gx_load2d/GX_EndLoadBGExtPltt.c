/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 GXi_DmaId[];
s32 MI_WaitDma();
extern u8 sExtPlttLoad_gx_load2d[];
s32 GX_SetBankForBGExtPltt();

void GX_EndLoadBGExtPltt(void) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        MI_WaitDma(t0, -1);
    }
    GX_SetBankForBGExtPltt(*(u32 *)((u8 *)sExtPlttLoad_gx_load2d + 0x14));
    *(u32 *)((u8 *)sExtPlttLoad_gx_load2d + 0x14) = 0;
    *(u32 *)((u8 *)sExtPlttLoad_gx_load2d + 0x10) = 0;
    *(u32 *)((u8 *)sExtPlttLoad_gx_load2d + 0xc) = 0;
}

#pragma thumb reset
