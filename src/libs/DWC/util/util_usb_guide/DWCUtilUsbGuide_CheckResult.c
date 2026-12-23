#include <nitro/types.h>

#pragma thumb on

extern u8 sIsAccepted_util_usb_guide;
s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(u32 fn);
void DWCUtilUsbGuide_BeginClose(void);

void DWCUtilUsbGuide_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        sIsAccepted_util_usb_guide = 1;
        break;
    default:
        return;
    }
    DWCUtil_SetState((u32)DWCUtilUsbGuide_BeginClose);
}

#pragma thumb reset
