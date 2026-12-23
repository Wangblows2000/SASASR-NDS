/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();
extern u8 sWork_util_bg[];
s32 MIi_CpuCopyFast();
void DWCUtilBg_UploadScreen();
s32 DWCUtilTask_Add();

void DWCUtilBg_CreateScreenBuffer(s32 p0) {
    s32 t0 = DWCUtilHeap_Alloc(0x608, 4);
    *(u32 *)sWork_util_bg = t0;
    MIi_CpuCopyFast(p0, (t0 + 0x4), 0x600);
    s32 t1 = DWCUtilTask_Add(1, (u32)DWCUtilBg_UploadScreen, 0, 0x78);
    *(u32 *)*(u32 *)sWork_util_bg = t1;
}

#pragma thumb reset
