/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
void DWCUtilMoveWait_Main();
s32 DWCUtil_SetState();

void DWCUtilMoveWait_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        DWCUtil_SetState((u32)DWCUtilMoveWait_Main, -2);
    }
}

#pragma thumb reset
