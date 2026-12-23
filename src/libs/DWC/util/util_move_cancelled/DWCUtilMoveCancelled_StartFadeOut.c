/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_Start();
void DWCUtilMoveCancelled_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilMoveCancelled_StartFadeOut(void) {
    DWCUtilFade_Start(3, 1, 1, 8);
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState((u32)DWCUtilMoveCancelled_WaitFadeOut);
}

#pragma thumb reset
