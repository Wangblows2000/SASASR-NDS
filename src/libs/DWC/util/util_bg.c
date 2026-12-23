#include <nitro/types.h>
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"

#pragma thumb on

void DWCUtilBg_RequestScreenUpload(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_bg) + 0x604) = 1;
}

void DWCUtilBg_CopyToScreenBuffer(const u16 *src, s32 x, s32 w, s32 h) {
    s32 i;
    u16 *dst = (u16 *)((*(u8 * *)&sWork_util_bg) + 4) + x;
    for (i = 0; i < h; i++) {
        MIi_CpuCopy16(src, dst, w * 2);
        src += 0x20;
        dst += 0x20;
    }
}

void DWCUtilBg_UploadScreen(void) {
    s32 t0 = *(u32 *)((u8 *)&sWork_util_bg);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_bg) + 0x604) != 0) {
        DC_FlushRange((void *)(t0 + 0x4), 0x600);
        GX_LoadBG2Scr((*(u32 *)((u8 *)&sWork_util_bg) + 0x4), 0, 0x600);
        *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_bg) + 0x604) = 0;
    }
}

void DWCUtilBg_TransferPaletteRow(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)((u8 *)&sWork_util_bg) + 0x4) = ((s32)p0 + ((s32)p1 << 5));
    *(u32 *)((u8 *)((u8 *)&sWork_util_bg) + 0x8) = (((s32)p2 << 5) + 0x5000000);
    DWCUtilTask_Add(1, (u32)DWCUtilBg_UploadPaletteRow, 0, 0x78);
}

void DWCUtilBg_UploadPaletteRow(s32 p0) {
    MIi_CpuCopy16((const void *)*(u32 *)((u8 *)((u8 *)&sWork_util_bg) + 0x4), (void *)*(u32 *)((u8 *)((u8 *)&sWork_util_bg) + 0x8), 0x20);
    DWCUtilTask_DeleteLater(1, p0);
}

void DWCUtilBg_TransferPalette(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&sWork_util_bg) + 0x4) = p0;
    DWCUtilTask_Add(1, (u32)DWCUtilBg_UploadPalette, 0, 0x78);
}

void DWCUtilBg_UploadPalette(s32 p0) {
    MIi_CpuCopy16((const void *)*(u32 *)((u8 *)((u8 *)&sWork_util_bg) + 0x4), (void *)0x5000000, 0x200);
    DWCUtilTask_DeleteLater(1, p0);
}

#pragma thumb reset

