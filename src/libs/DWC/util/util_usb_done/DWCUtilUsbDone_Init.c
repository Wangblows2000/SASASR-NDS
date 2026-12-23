/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTimer_util_usb_done[];
s32 DWCUtilUsbDone_LoadGraphics();
s32 DWCUtilHeadline_Show();
s32 DWCUtil_DrawMessage();
s32 DWCUtilSound_PlaySe();
void DWCUtilUsbDone_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilUsbDone_Init(void) {
    *(u8 *)sTimer_util_usb_done = 0;
    DWCUtilUsbDone_LoadGraphics(sTimer_util_usb_done, 0);
    DWCUtilHeadline_Show(8);
    DWCUtil_DrawMessage(0x29);
    DWCUtilSound_PlaySe(0x10);
    DWCUtil_SetState((u32)DWCUtilUsbDone_StartFadeIn);
}

#pragma thumb reset
