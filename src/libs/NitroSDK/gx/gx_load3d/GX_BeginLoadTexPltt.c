/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_ResetBankForTexPltt();
extern u8 sTexLoad_gx_load3d[];
extern u8 sTexPlttStartAddrTable[];

void GX_BeginLoadTexPltt(void) {
    s32 t0 = GX_ResetBankForTexPltt();
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0xc) = t0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x8) = (*(u16 *)((u8 *)sTexPlttStartAddrTable + (((s32)t0 >> 4) << 1)) << 0xc);
}

#pragma thumb reset
