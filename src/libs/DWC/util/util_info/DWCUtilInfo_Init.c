/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilInfo_LoadGraphics();
s32 DWCUtilHeadline_Show();
s32 DWCUtil_DrawTopMessage();
s32 DWCUtilInfo_DrawSystemInfo();
void DWCUtilInfo_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilInfo_Init(void) {
    DWCUtilInfo_LoadGraphics();
    DWCUtilHeadline_Show(0x11);
    DWCUtil_DrawTopMessage(0x3a, -1, 0);
    DWCUtilInfo_DrawSystemInfo();
    DWCUtil_SetState((u32)DWCUtilInfo_StartFadeIn);
}

#pragma thumb reset
