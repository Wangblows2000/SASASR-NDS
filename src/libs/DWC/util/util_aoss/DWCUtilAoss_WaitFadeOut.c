#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_aoss;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilAossClient_Finish(BOOL a);
void DWCUtilIcon_Destroy(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilSelectMethod_Init(void);
void DWCUtilAossDone_Init(void);

void DWCUtilAoss_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sWork_util_aoss == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilAossClient_Finish(sWork_util_aoss != 0 ? TRUE : FALSE);
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if (sWork_util_aoss == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sWork_util_aoss == 0) {
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState(DWCUtilSelectMethod_Init);
    } else {
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState(DWCUtilAossDone_Init);
    }
}

#pragma thumb reset
