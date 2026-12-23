/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilScrollBar_Disable();
s32 DWCUtilFade_StartTimer();
void DWCUtilSettingList_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilSettingList_BeginClose(void) {
    DWCUtilScrollBar_Disable();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilSettingList_StartFadeOut);
}

#pragma thumb reset
