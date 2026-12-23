/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
s32 DWCUtilButtonBar_EnableInput();
void DWCUtilMoveWarning_Main();
s32 DWCUtil_SetState();

void DWCUtilMoveWarning_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        DWCUtilButtonBar_EnableInput(t0, -2);
        DWCUtil_SetState((u32)DWCUtilMoveWarning_Main);
    }
}

#pragma thumb reset
