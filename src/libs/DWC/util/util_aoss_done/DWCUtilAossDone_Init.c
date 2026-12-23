/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTimer_util_aoss_done[];
s32 DWCUtilAossDone_LoadGraphics();
s32 DWCUtilHeadline_ShowConnectionSettings();
s32 DWCUtil_DrawMessage();
s32 DWCUtilSound_PlaySe();
void DWCUtilAossDone_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilAossDone_Init(void) {
    *(u8 *)sTimer_util_aoss_done = 0;
    DWCUtilAossDone_LoadGraphics(sTimer_util_aoss_done, 0);
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawMessage(0x23);
    DWCUtilSound_PlaySe(0x10);
    DWCUtil_SetState((u32)DWCUtilAossDone_StartFadeIn);
}

#pragma thumb reset
