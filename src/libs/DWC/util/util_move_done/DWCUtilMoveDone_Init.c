/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveDone_SetBgPriorities();
s32 DWCUtil_DrawMessage();
void DWCUtilMoveDone_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilMoveDone_Init(void) {
    DWCUtilMoveDone_SetBgPriorities();
    DWCUtil_DrawMessage(0x1f);
    DWCUtil_SetState((u32)DWCUtilMoveDone_StartFadeIn);
}

#pragma thumb reset
