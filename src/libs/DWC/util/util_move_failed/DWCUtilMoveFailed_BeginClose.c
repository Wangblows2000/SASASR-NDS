/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_DisableInput();
s32 DWCUtilFade_StartTimer();
void DWCUtilMoveFailed_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilMoveFailed_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilMoveFailed_StartFadeOut);
}

#pragma thumb reset
