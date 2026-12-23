#include <nitro/types.h>

#pragma thumb on

BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilStepBar_IsClosed(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
void DWCUtil_SetSceneArgs(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilSettingList_Init(void);
void DWCUtilTopMenu_Init(void);

void DWCUtilConnectDone_WaitFadeOut(void) {
    s32 v;
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilStepBar_IsClosed()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtil_ClearTopMessage();
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_SetTransition(2, 1);
    DWCUtil_GetSceneArgs(NULL, &v);
    if (v == 0) {
        DWCUtil_SetSceneArgs(0, 0);
        DWCUtil_SetState(DWCUtilSettingList_Init);
        return;
    }
    DWCUtil_SetState(DWCUtilTopMenu_Init);
}

#pragma thumb reset
