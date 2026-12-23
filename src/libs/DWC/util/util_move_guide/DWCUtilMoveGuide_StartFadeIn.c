/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_Start();
s32 DWCUtilGx_ShowPlanes();
void DWCUtilMoveGuide_WaitFadeIn();
s32 DWCUtil_SetState();

void DWCUtilMoveGuide_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilMoveGuide_WaitFadeIn);
}

#pragma thumb reset
