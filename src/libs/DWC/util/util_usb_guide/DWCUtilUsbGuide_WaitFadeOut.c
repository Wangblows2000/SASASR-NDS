#include <nitro/types.h>

#pragma thumb on

extern u8 sIsAccepted_util_usb_guide;
s32 DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(u32 fn);
void DWCUtilConnection_Init(void);
void DWCUtilUsbConnect_Init(void);

void DWCUtilUsbGuide_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0) == 0) {
        if (sIsAccepted_util_usb_guide == 0 && DWCUtilFade_IsActive(1) != 0) {
            return;
        }
        if (DWCUtilButtonBar_IsClosed()) {
            DWCUtilText_DestroyBgCanvasOfScreen(0);
            if (sIsAccepted_util_usb_guide == 0) {
                DWCUtil_ClearTopMessage();
                DWCUtilGx_HidePlanes(1, 1);
            }
            DWCUtilGx_HidePlanes(0, 0x15);
            if (sIsAccepted_util_usb_guide == 0) {
                DWCUtil_SetTransition(2, 1);
                DWCUtil_SetState((u32)DWCUtilConnection_Init);
            } else {
                DWCUtil_SetTransition(2, 1);
                DWCUtil_SetState((u32)DWCUtilUsbConnect_Init);
            }
        }
    }
}

#pragma thumb reset
