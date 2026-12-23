#include <nitro/types.h>

#pragma thumb on

extern u8 sResult_util_usb_connect;
void DWCUtilSound_StopSe(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilUsbSearch_SetCallback(s32 a);
void DWCUtilMessageBox_Open(u32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtil_SetState(u32 fn);
void DWCUtilUsbConnect_WaitMessageResult(void);
void DWCUtilUsbConnect_BeginClose(void);
void DWCUtilUsbConnect_WaitRetryResult(void);

void DWCUtilUsbConnect_OnUsbResult(s32 sel) {
    if (sResult_util_usb_connect != 0) {
        return;
    }
    switch (sel) {
    case 0:
        sResult_util_usb_connect = 3;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(0x12);
        DWCUtilMessageBox_Open(0x10, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitMessageResult);
        break;
    case 1:
        sResult_util_usb_connect = 1;
        DWCUtilSound_StopSe();
        DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
        break;
    case 2:
        DWCUtilSound_StopSe();
        DWCUtilUsbSearch_SetCallback(0);
        DWCUtilMessageBox_Open(0x11, 0, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitRetryResult);
        break;
    case 3:
        sResult_util_usb_connect = 2;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(9);
        DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
        break;
    }
}

#pragma thumb reset
