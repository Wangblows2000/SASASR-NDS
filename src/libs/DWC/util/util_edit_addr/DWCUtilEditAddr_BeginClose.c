/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_StartTimer();
void DWCUtilEditAddr_CloseKeypad();
s32 DWCUtil_SetState();

void DWCUtilEditAddr_BeginClose(void) {
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilEditAddr_CloseKeypad);
}

#pragma thumb reset
