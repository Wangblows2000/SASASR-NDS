/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilButtonBar_Close();
extern u8 sResult_util_usb_connect[];
s32 DWCUtilFade_Start();
void DWCUtilUsbConnect_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilUsbConnect_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if ((u32)((u32)((*(u8 *)sResult_util_usb_connect + 0xfe) << 0x18) >> 0x18) <= (u32)1) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitFadeOut);
    }
}

#pragma thumb reset
