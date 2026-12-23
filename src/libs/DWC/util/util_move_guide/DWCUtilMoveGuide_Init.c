/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveGuide_SetBgPriorities();
s32 DWCUtil_DrawMessage();
void DWCUtilMoveGuide_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilMoveGuide_Init(void) {
    DWCUtilMoveGuide_SetBgPriorities();
    DWCUtil_DrawMessage(0x1a);
    DWCUtil_SetState((u32)DWCUtilMoveGuide_StartFadeIn);
}

#pragma thumb reset
