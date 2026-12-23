/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTimer_util_rakuraku_done[];
s32 DWCUtilRakuRakuDone_LoadGraphics();
s32 DWCUtilHeadline_ShowConnectionSettings();
s32 DWCUtil_DrawMessage();
s32 DWCUtilSound_PlaySe();
void DWCUtilRakuRakuDone_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuDone_Init(void) {
    *(u8 *)sTimer_util_rakuraku_done = 0;
    DWCUtilRakuRakuDone_LoadGraphics(sTimer_util_rakuraku_done, 0);
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawMessage(0x26);
    DWCUtilSound_PlaySe(0x10);
    DWCUtil_SetState((u32)DWCUtilRakuRakuDone_StartFadeIn);
}

#pragma thumb reset
