/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 kFiles_util_step_bar[];
s32 DWCUtil_LocalizePath();
s32 DWCUtilFile_Load();
extern u8 sState_util_step_bar[];
void DWCUtilStepBar_UploadPictureTask();
s32 DWCUtilTask_Add();

void DWCUtilStepBar_LoadPicture(s32 p0) {
    s32 t0 = DWCUtil_LocalizePath(*(u32 *)((u8 *)kFiles_util_step_bar + ((s32)p0 << 2)), ((s32)p0 << 2));
    s32 t1 = DWCUtilFile_Load(t0, 0, 4);
    *(u32 *)sState_util_step_bar = t1;
    DWCUtilTask_Add(1, (u32)DWCUtilStepBar_UploadPictureTask, 0, 0x78);
}

#pragma thumb reset
