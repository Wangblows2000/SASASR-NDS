#include <nitro/types.h>

#pragma thumb on

extern u8 sIsConfirmed_util_erase;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilOptMenu_Init(void);
void DWCUtilEraseDone_Init(void);

void DWCUtilErase_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sIsConfirmed_util_erase == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if (sIsConfirmed_util_erase == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sIsConfirmed_util_erase == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilOptMenu_Init);
    } else {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilEraseDone_Init);
    }
}

#pragma thumb reset
