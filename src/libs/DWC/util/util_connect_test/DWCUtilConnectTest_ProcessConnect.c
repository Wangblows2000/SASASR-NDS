#include <nitro/types.h>

#pragma thumb on

extern u8 sIsConnected_util_connect_test;
s32 DWC_AC_Process(void);
void DWCUtilLinkIcon_Destroy(void);
void DWCUtilSound_StopSe(void);
void DWC_AC_GetStatus(void);
void DWCUtilError_SetCode(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilTask_DeleteLater(void *p, void *cb);
void DWCUtilConnectTest_StartFadeOut(void);

void DWCUtilConnectTest_ProcessConnect(void *cb) {
    s32 r = DWC_AC_Process();
    if (r == 0) {
        return;
    }
    DWCUtilLinkIcon_Destroy();
    DWCUtilSound_StopSe();
    if (r > 0) {
        sIsConnected_util_connect_test = 1;
        DWCUtilSound_PlaySe(0x11);
    } else {
        DWC_AC_GetStatus();
        DWCUtilError_SetCode();
        DWCUtilSound_PlaySe(0x12);
    }
    DWCUtil_SetState(DWCUtilConnectTest_StartFadeOut);
    DWCUtilTask_DeleteLater(NULL, cb);
}

#pragma thumb reset
