/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilButtonBar_IsClosed();
s32 DWCUtilText_DestroyBgCanvasOfScreen();
s32 DWCUtilGx_HidePlanes();
s32 DWCUtil_SetTransition();
void DWCUtilMoveWait_Init();
s32 DWCUtil_SetState();

void DWCUtilMoveGuide_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        s32 t1 = DWCUtilButtonBar_IsClosed();
        if (t1 != 0) {
            DWCUtilText_DestroyBgCanvasOfScreen(0);
            DWCUtilGx_HidePlanes(0, 0x15);
            DWCUtil_SetTransition(0, 1);
            DWCUtil_SetState((u32)DWCUtilMoveWait_Init);
        }
    }
}

#pragma thumb reset
