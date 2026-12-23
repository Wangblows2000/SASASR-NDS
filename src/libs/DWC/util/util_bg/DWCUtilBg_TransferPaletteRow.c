/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_bg[];
void DWCUtilBg_UploadPaletteRow();
s32 DWCUtilTask_Add();

void DWCUtilBg_TransferPaletteRow(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)sWork_util_bg + 0x4) = ((s32)p0 + ((s32)p1 << 5));
    *(u32 *)((u8 *)sWork_util_bg + 0x8) = (((s32)p2 << 5) + 0x5000000);
    DWCUtilTask_Add(1, (u32)DWCUtilBg_UploadPaletteRow, 0, 0x78);
}

#pragma thumb reset
