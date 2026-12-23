#include <nitro/types.h>

#pragma thumb on

extern u8 sGoNext_util_rakuraku_push2;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilIcon_Destroy(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtilRakuRakuClient_Stop(void);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilSelectMethod_Init(void);
void DWCUtilRakuRakuDone_Init(void);

void DWCUtilRakuRakuPush2_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sGoNext_util_rakuraku_push2 == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if (sGoNext_util_rakuraku_push2 == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilRakuRakuClient_Stop();
    if (sGoNext_util_rakuraku_push2 == 0) {
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState(DWCUtilSelectMethod_Init);
        return;
    }
    DWCUtil_SetTransition(0, 0);
    DWCUtil_SetState(DWCUtilRakuRakuDone_Init);
}

#pragma thumb reset
