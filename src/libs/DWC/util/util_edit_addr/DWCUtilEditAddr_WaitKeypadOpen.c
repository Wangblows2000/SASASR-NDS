/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilKeypad_GetPressedCode();
void DWCUtilEditAddr_Main();
s32 DWCUtil_SetState();

void DWCUtilEditAddr_WaitKeypadOpen(void) {
    s32 t0 = DWCUtilKeypad_GetPressedCode();
    if (t0 != 0x1f) {
        DWCUtil_SetState((u32)DWCUtilEditAddr_Main);
    }
}

#pragma thumb reset
