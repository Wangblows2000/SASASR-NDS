#include <nitro/types.h>

#pragma thumb on

extern u8 sResult_util_usb_connect;
s32 DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilUsbSearch_Stop(void);
void DWCUtilIcon_Destroy(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(u32 fn);
void DWCUtilConnection_Init(void);
void DWCUtilUsbGuide_Init(void);
void DWCUtilUsbDone_Init(void);

void DWCUtilUsbConnect_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0) == 0) {
        if (sResult_util_usb_connect == 2 && DWCUtilFade_IsActive(1) != 0) {
            return;
        }
        if (DWCUtilButtonBar_IsClosed()) {
            DWCUtilUsbSearch_Stop();
            DWCUtilIcon_Destroy();
            DWCUtilText_DestroyBgCanvasOfScreen(0);
            if ((u8)(sResult_util_usb_connect + 0xfe) <= 1) {
                DWCUtil_ClearTopMessage();
                DWCUtilGx_HidePlanes(1, 1);
            }
            DWCUtilGx_HidePlanes(0, 0x15);
            if (sResult_util_usb_connect == 2) {
                DWCUtil_SetTransition(2, 1);
                DWCUtil_SetState((u32)DWCUtilConnection_Init);
            } else if (sResult_util_usb_connect == 3) {
                DWCUtil_SetTransition(2, 1);
                DWCUtil_SetState((u32)DWCUtilUsbGuide_Init);
            } else {
                DWCUtil_SetTransition(0, 0);
                DWCUtil_SetState((u32)DWCUtilUsbDone_Init);
            }
        }
    }
}

#pragma thumb reset
