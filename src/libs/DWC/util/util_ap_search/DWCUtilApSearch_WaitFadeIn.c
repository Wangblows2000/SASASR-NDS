/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtil_ShowButtonBar();
void DWCUtilApSearch_WaitButtonsOpen();
s32 DWCUtil_SetState();

void DWCUtilApSearch_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar(1);
            DWCUtil_SetState((u32)DWCUtilApSearch_WaitButtonsOpen);
        }
    }
}

#pragma thumb reset
