#include <nitro/types.h>

#pragma thumb on

extern u8 sIsConfirmed_util_erase;
void DWCUtilErase_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_DrawMessage(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilErase_StartFadeIn(void);

void DWCUtilErase_Init(void) {
    sIsConfirmed_util_erase = 0;
    DWCUtilErase_LoadGraphics();
    DWCUtilHeadline_Show(0x12);
    DWCUtil_DrawTopMessage(0x3b, -1, 0);
    DWCUtil_DrawMessage(0x17);
    DWCUtil_SetState(DWCUtilErase_StartFadeIn);
}

#pragma thumb reset
