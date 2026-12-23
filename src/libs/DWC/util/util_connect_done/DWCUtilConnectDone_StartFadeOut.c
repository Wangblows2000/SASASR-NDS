#include <nitro/types.h>

#pragma thumb on

void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
void DWCUtilStepBar_Close(void);
void DWCUtilFade_Start(s32 a, s32 b, s32 c, s32 d);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilConnectDone_WaitFadeOut(void);

void DWCUtilConnectDone_StartFadeOut(void) {
    s32 v;
    DWCUtil_GetSceneArgs(NULL, &v);
    if (v != 0) {
        DWCUtilStepBar_Close();
    }
    DWCUtilFade_Start(3, 1, 1, 8);
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState(DWCUtilConnectDone_WaitFadeOut);
}

#pragma thumb reset
