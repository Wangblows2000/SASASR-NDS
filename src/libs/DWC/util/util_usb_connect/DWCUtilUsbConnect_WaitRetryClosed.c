/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_IsOpen();
extern u8 sResult_util_usb_connect[];
void DWCUtilUsbConnect_BeginClose();
s32 DWCUtil_SetState();
s32 DWCUtilSound_PlaySe();
s32 DWCUtilButtonBar_EnableInput();
void DWCUtilUsbConnect_OnUsbResult();
s32 DWCUtilUsbSearch_SetCallback();
void DWCUtilUsbConnect_Main();

void DWCUtilUsbConnect_WaitRetryClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        if (*(u8 *)sResult_util_usb_connect == 1) {
            DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
            return;
        }
        DWCUtilSound_PlaySe(0xb);
        DWCUtilButtonBar_EnableInput();
        *(u8 *)sResult_util_usb_connect = 0;
        DWCUtilUsbSearch_SetCallback((u32)DWCUtilUsbConnect_OnUsbResult);
        DWCUtil_SetState((u32)DWCUtilUsbConnect_Main);
    }
}

#pragma thumb reset
