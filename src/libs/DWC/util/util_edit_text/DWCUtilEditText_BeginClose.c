/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_StartTimer();
void DWCUtilEditText_CloseKeyboard();
s32 DWCUtil_SetState();

void DWCUtilEditText_BeginClose(void) {
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilEditText_CloseKeyboard);
}

#pragma thumb reset
