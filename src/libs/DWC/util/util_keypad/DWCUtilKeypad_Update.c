/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilKeypad_UpdateTouchStart();
s32 DWCUtilKeypad_UpdateTouchEnd();
s32 DWCUtilKeypad_UpdateTouchHold();
s32 DWCUtilKeypad_UpdateButtons();

void DWCUtilKeypad_Update(void) {
    DWCUtilKeypad_UpdateTouchStart();
    DWCUtilKeypad_UpdateTouchEnd();
    DWCUtilKeypad_UpdateTouchHold();
    DWCUtilKeypad_UpdateButtons();
}

#pragma thumb reset
