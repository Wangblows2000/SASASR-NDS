/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilRakuRakuClient_Start();
s32 DWCUtil_ShowButtonBar();
void DWCUtilRakuRakuStart_WaitButtonsOpen();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuStart_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtilRakuRakuClient_Start();
            DWCUtil_ShowButtonBar(1);
            DWCUtil_SetState((u32)DWCUtilRakuRakuStart_WaitButtonsOpen);
        }
    }
}

#pragma thumb reset
