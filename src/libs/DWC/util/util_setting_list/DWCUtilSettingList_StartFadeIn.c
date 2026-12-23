/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_Start();
s32 DWCUtilGx_ShowPlanes();
void DWCUtilSettingList_WaitFadeIn();
s32 DWCUtil_SetState();

void DWCUtilSettingList_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x1d, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x1d);
    DWCUtil_SetState((u32)DWCUtilSettingList_WaitFadeIn);
}

#pragma thumb reset
