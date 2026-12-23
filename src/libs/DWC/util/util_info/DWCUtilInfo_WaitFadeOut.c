/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilButtonBar_IsClosed();
s32 DWCUtilText_DestroyBgCanvasOfScreen();
s32 DWCUtil_ClearTopMessage();
s32 DWCUtilGx_HidePlanes();
s32 DWCUtil_SetTransition();
void DWCUtilOptMenu_Init();
s32 DWCUtil_SetState();

void DWCUtilInfo_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            s32 t2 = DWCUtilButtonBar_IsClosed();
            if (t2 != 0) {
                DWCUtilText_DestroyBgCanvasOfScreen(0);
                DWCUtil_ClearTopMessage();
                DWCUtilGx_HidePlanes(1, 1);
                DWCUtilGx_HidePlanes(0, 0x15);
                DWCUtil_SetTransition(0, 1);
                DWCUtil_SetState((u32)DWCUtilOptMenu_Init);
            }
        }
    }
}

#pragma thumb reset
