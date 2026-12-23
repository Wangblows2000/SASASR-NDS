/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_step_bar[];
s32 DC_FlushRange();
s32 GXS_LoadBG1Scr();
s32 DWCUtilFile_Unload();
s32 DWCUtilTask_DeleteLater();

void DWCUtilStepBar_UploadPictureTask(s32 p0) {
    DC_FlushRange(*(u32 *)sState_util_step_bar, 0x600);
    GXS_LoadBG1Scr(*(u32 *)sState_util_step_bar, 0, 0x600);
    DWCUtilFile_Unload(*(u32 *)sState_util_step_bar);
    DWCUtilTask_DeleteLater(1, p0);
}

#pragma thumb reset
