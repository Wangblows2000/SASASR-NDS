/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtil_ShowButtonBar();
void DWCUtilMoveGuide_WaitButtonsOpen();
s32 DWCUtil_SetState();

void DWCUtilMoveGuide_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar(4);
            DWCUtil_SetState((u32)DWCUtilMoveGuide_WaitButtonsOpen);
        }
    }
}

#pragma thumb reset
