#include <nitro/types.h>

#pragma thumb on

extern u8 sIsConnected_util_connect_test;
u8 *DWCUtilConfig_GetData(void);
BOOL DWC_AC_Destroy(void);
void *DWCi_BACKUPlGetWifi(void);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DWCUtilIcon_Destroy(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilError_Init(void);
void DWCUtilConnectDone_Init(void);

void DWCUtilConnectTest_WaitCleanup(void) {
    u8 *p = DWCUtilConfig_GetData();
    if (!DWC_AC_Destroy()) {
        return;
    }
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), p + 0xf0, 0xe);
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), p + 0x1f0, 0xe);
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sIsConnected_util_connect_test == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilError_Init);
        return;
    }
    DWCUtil_SetTransition(0, 1);
    DWCUtil_SetState(DWCUtilConnectDone_Init);
}

#pragma thumb reset
