/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_bg[];
s32 MIi_CpuCopy16();
s32 DWCUtilTask_DeleteLater();

void DWCUtilBg_UploadPaletteRow(s32 p0) {
    MIi_CpuCopy16(*(u32 *)((u8 *)sWork_util_bg + 0x4), *(u32 *)((u8 *)sWork_util_bg + 0x8), 0x20);
    DWCUtilTask_DeleteLater(1, p0);
}

#pragma thumb reset
