/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sResult_util_usb_connect[];
s32 DWCUtilButtonBar_GetPressed();
s32 DWCUtilSound_StopSe();
s32 DWCUtilSound_PlaySe();
void DWCUtilUsbConnect_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilUsbConnect_CheckResult(void) {
    s32 t0 = *(u8 *)sResult_util_usb_connect;
    if (t0 == 0) {
        s32 t1 = DWCUtilButtonBar_GetPressed(t0);
        if (t1 == 0) {
            *(u8 *)sResult_util_usb_connect = 2;
            DWCUtilSound_StopSe(2);
            DWCUtilSound_PlaySe(7);
            DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
        }
    }
}

#pragma thumb reset
