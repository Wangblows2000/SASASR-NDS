#include <nitro/types.h>

#pragma thumb on

extern u8 sIsConnected_util_connect_test;
void DWCUtilConnectTest_LoadGraphics(void);
void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtil_DrawMessage(s32 a);
void DWCUtilIcon_Create(s32 a);
void DWCUtilConnectTest_StartConnect(void);
void DWCUtilLinkIcon_Create(s32 a);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilConnectTest_StartFadeIn(void);

void DWCUtilConnectTest_Init(void) {
    s32 v;
    s32 z = 0;
    sIsConnected_util_connect_test = z;
    DWCUtilConnectTest_LoadGraphics();
    DWCUtil_GetSceneArgs(NULL, &v);
    if (v == 0) {
        DWCUtil_DrawTopMessage(0x31, -1, z);
    }
    DWCUtil_ShowStepBar(2);
    if (v == 0) {
        DWCUtilHeadline_ShowConnectionSettings();
    }
    DWCUtil_DrawMessage(0x2c);
    DWCUtilIcon_Create(0);
    DWCUtilConnectTest_StartConnect();
    DWCUtilLinkIcon_Create(0);
    DWCUtilSound_PlaySe(0xc);
    DWCUtil_SetState(DWCUtilConnectTest_StartFadeIn);
}

#pragma thumb reset
