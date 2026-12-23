/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
s32 DWCUtilStepBar_IsMoving();
s32 DWCUtilButtonBar_EnableInput();
void DWCUtilConnection_Main();
s32 DWCUtil_SetState();

void DWCUtilConnection_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        s32 t1 = DWCUtilStepBar_IsMoving(t0, -2);
        if (t1 != 1) {
            DWCUtilButtonBar_EnableInput();
            DWCUtil_SetState((u32)DWCUtilConnection_Main);
        }
    }
}

#pragma thumb reset
