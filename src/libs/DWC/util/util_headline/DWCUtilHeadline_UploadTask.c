/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sBuffer_util_headline[];
s32 DC_FlushRange();
s32 GX_LoadBG1Scr();
s32 DWCUtilTask_DeleteLater();

void DWCUtilHeadline_UploadTask(s32 p0) {
    DC_FlushRange(*(u32 *)sBuffer_util_headline, 0xc0);
    GX_LoadBG1Scr(*(u32 *)sBuffer_util_headline, 0, 0xc0);
    DWCUtilTask_DeleteLater(1, p0);
}

#pragma thumb reset
