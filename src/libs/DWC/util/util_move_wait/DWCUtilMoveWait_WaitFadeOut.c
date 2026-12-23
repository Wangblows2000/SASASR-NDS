#include <nitro/types.h>

#pragma thumb on

extern u8 sResult_util_move_wait;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
BOOL DWCUtilChildSender_IsStopped(void);
void DWCUtilIcon_Destroy(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilOptMenu_Init(void);
void DWCUtilMoveFailed_Init(void);
void DWCUtilMoveConfirm_Init(void);

void DWCUtilMoveWait_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sResult_util_move_wait == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    if (sResult_util_move_wait == 0 && !DWCUtilChildSender_IsStopped()) {
        return;
    }
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if (sResult_util_move_wait == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sResult_util_move_wait == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilOptMenu_Init);
    } else if (sResult_util_move_wait == 2) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilMoveFailed_Init);
    } else {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilMoveConfirm_Init);
    }
}

#pragma thumb reset
