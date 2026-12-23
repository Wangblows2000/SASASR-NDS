/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_ResetBankForTex();
extern u8 sTexLoad_gx_load3d[];
extern u8 sTexStartAddrTable[];
extern u8 data_021027d2[];
extern u8 data_021027d4[];

void GX_BeginLoadTex(void) {
    s32 t0 = GX_ResetBankForTex();
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x14) = t0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x4) = (*(u16 *)((u8 *)sTexStartAddrTable + (t0 * 6)) << 0xc);
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x18) = (*(u16 *)((u8 *)data_021027d2 + (t0 * 6)) << 0xc);
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x1c) = (*(u16 *)((u8 *)data_021027d4 + (t0 * 6)) << 0xc);
}

#pragma thumb reset
