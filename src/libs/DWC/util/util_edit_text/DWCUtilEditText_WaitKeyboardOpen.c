/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilKeyboard_GetPressedChar();
void DWCUtilEditText_Main();
s32 DWCUtil_SetState();

void DWCUtilEditText_WaitKeyboardOpen(void) {
    s32 t0 = DWCUtilKeyboard_GetPressedChar();
    if (t0 != 0xff) {
        DWCUtil_SetState((u32)DWCUtilEditText_Main);
    }
}

#pragma thumb reset
