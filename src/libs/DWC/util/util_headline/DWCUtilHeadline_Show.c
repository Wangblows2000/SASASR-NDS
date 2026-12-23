/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 kFiles_util_headline[];
s32 DWCUtil_LocalizePath();
s32 DWCUtilFile_Load();
extern u8 sBuffer_util_headline[];
s32 MIi_CpuCopyFast();
s32 DWCUtilFile_Unload();
void DWCUtilHeadline_UploadTask();
s32 DWCUtilTask_Add();

void DWCUtilHeadline_Show(s32 p0) {
    s32 t0 = DWCUtil_LocalizePath(*(u32 *)((u8 *)kFiles_util_headline + ((s32)p0 << 2)), ((s32)p0 << 2));
    s32 t1 = DWCUtilFile_Load(t0, 0, 4);
    MIi_CpuCopyFast(t1, *(u32 *)sBuffer_util_headline, 0xc0);
    DWCUtilFile_Unload(t1);
    DWCUtilTask_Add(1, (u32)DWCUtilHeadline_UploadTask, 0, 0x78);
}

#pragma thumb reset
