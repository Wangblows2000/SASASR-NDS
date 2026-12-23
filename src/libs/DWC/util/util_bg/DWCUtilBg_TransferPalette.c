/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_bg[];
void DWCUtilBg_UploadPalette();
s32 DWCUtilTask_Add();

void DWCUtilBg_TransferPalette(s32 p0) {
    *(u32 *)((u8 *)sWork_util_bg + 0x4) = p0;
    DWCUtilTask_Add(1, (u32)DWCUtilBg_UploadPalette, 0, 0x78);
}

#pragma thumb reset
