/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilKeyboard_UpdateTouchStart();
s32 DWCUtilKeyboard_UpdateTouchEnd();
s32 DWCUtilKeyboard_UpdateTouchHold();
s32 DWCUtilKeyboard_UpdateButtons();

void DWCUtilKeyboard_Update(void) {
    DWCUtilKeyboard_UpdateTouchStart();
    DWCUtilKeyboard_UpdateTouchEnd();
    DWCUtilKeyboard_UpdateTouchHold();
    DWCUtilKeyboard_UpdateButtons();
}

#pragma thumb reset
