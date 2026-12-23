/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtil_ShowButtonBar();
void DWCUtilRakuRakuPush2_WaitButtonsOpen();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuPush2_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_ShowButtonBar(1);
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_WaitButtonsOpen);
    }
}

#pragma thumb reset
