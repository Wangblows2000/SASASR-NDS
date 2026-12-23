#include <nitro/types.h>

#pragma thumb on

extern u8 sResult_util_move_send;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilChildSender_IsStopped(void);
void DWCUtilLinkIcon_Destroy(void);
void DWCUtilIcon_Destroy(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveFailed_Init(void);
void DWCUtilMoveCancelled_Init(void);
void DWCUtilMoveDone_Init(void);

void DWCUtilMoveSend_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilChildSender_IsStopped()) {
        return;
    }
    DWCUtilLinkIcon_Destroy();
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_SetTransition(0, 1);
    if (sResult_util_move_send == 0) {
        DWCUtil_SetState(DWCUtilMoveFailed_Init);
    } else if (sResult_util_move_send == 2) {
        DWCUtil_SetState(DWCUtilMoveCancelled_Init);
    } else {
        DWCUtil_SetState(DWCUtilMoveDone_Init);
    }
}

#pragma thumb reset
