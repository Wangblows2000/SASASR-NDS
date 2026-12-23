#include <nitro/types.h>

#pragma thumb on

void DWCUtilFade_Start(s32 a, s32 b, s32 c, s32 d);
void DWCUtilGx_ShowPlanes(s32 a, s32 b);
void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilConnectTest_WaitFadeIn(void);

void DWCUtilConnectTest_StartFadeIn(void) {
    s32 v;
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_GetSceneArgs(NULL, &v);
    if (v == 0) {
        DWCUtilFade_Start(2, 1, 1, 8);
        DWCUtilGx_ShowPlanes(1, 1);
    }
    DWCUtil_SetState(DWCUtilConnectTest_WaitFadeIn);
}

#pragma thumb reset
