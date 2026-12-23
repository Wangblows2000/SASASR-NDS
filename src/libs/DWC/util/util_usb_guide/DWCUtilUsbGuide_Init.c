#include <nitro/types.h>

#pragma thumb on

extern u8 sIsAccepted_util_usb_guide;
void DWCUtilUsbGuide_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtil_DrawMessage(s32 a);
void DWCUtil_SetState(u32 fn);
void DWCUtilUsbGuide_StartFadeIn(void);

void DWCUtilUsbGuide_Init(void) {
    sIsAccepted_util_usb_guide = 0;
    DWCUtilUsbGuide_LoadGraphics();
    DWCUtilHeadline_Show(8);
    DWCUtil_DrawTopMessage(0x38, -1, 0);
    DWCUtil_ShowStepBar(1);
    DWCUtil_DrawMessage(0x27);
    DWCUtil_SetState((u32)DWCUtilUsbGuide_StartFadeIn);
}

#pragma thumb reset
