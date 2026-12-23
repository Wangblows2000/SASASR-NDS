#include <nitro/types.h>

#pragma thumb on

extern u8 sResult_util_usb_connect;
s32 DWCUtilMessageBox_GetResult(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilMessageBox_Close(void);
void DWCUtil_SetState(u32 fn);
void DWCUtilUsbConnect_WaitRetryClosed(void);

void DWCUtilUsbConnect_WaitRetryResult(void) {
    s32 x;
    switch (DWCUtilMessageBox_GetResult()) {
    case 1:
        sResult_util_usb_connect = 3;
        x = 6;
        break;
    case 0:
        sResult_util_usb_connect = 1;
        x = 7;
        break;
    default:
        return;
    }
    DWCUtilSound_PlaySe(x);
    DWCUtilMessageBox_Close();
    DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitRetryClosed);
}

#pragma thumb reset
