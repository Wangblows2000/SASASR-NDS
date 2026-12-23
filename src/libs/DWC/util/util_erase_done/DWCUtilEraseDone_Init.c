/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilEraseDone_LoadGraphics();
s32 DWCUtil_DrawMessage();
s32 DWCUtilConfig_EraseAll();
void DWCUtilEraseDone_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilEraseDone_Init(void) {
    DWCUtilEraseDone_LoadGraphics();
    DWCUtil_DrawMessage(0x19);
    DWCUtilConfig_EraseAll();
    DWCUtil_SetState((u32)DWCUtilEraseDone_StartFadeIn);
}

#pragma thumb reset
