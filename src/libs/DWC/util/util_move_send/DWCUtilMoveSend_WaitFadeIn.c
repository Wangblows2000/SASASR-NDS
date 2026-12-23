/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
void DWCUtilMoveSend_OnMultibootEvent();
s32 DWCUtilChildSender_SetCallback();
void DWCUtilMoveSend_Main();
s32 DWCUtil_SetState();

void DWCUtilMoveSend_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtilChildSender_SetCallback((u32)DWCUtilMoveSend_OnMultibootEvent);
        DWCUtil_SetState((u32)DWCUtilMoveSend_Main);
    }
}

#pragma thumb reset
