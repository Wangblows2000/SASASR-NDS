/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_Start();
void DWCUtilExit_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilExit_StartFadeOut(void) {
    DWCUtilFade_Start(3, 1, 0x3f, 0x14);
    DWCUtilFade_Start(3, 0, 0x3f, 0x14);
    DWCUtil_SetState((u32)DWCUtilExit_WaitFadeOut);
}

#pragma thumb reset
