#include <nitro/types.h>

#pragma thumb on

extern u8 sIsAccepted_util_move_warning;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilOptMenu_Init(void);
void DWCUtilMoveGuide_Init(void);

void DWCUtilMoveWarning_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sIsAccepted_util_move_warning == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if (sIsAccepted_util_move_warning == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sIsAccepted_util_move_warning == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilOptMenu_Init);
    } else {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilMoveGuide_Init);
    }
}

#pragma thumb reset
