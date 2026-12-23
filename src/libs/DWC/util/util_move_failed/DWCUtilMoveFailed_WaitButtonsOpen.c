/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
s32 DWCUtilChildSender_IsStopped();
s32 DWCUtilButtonBar_EnableInput();
void DWCUtilMoveFailed_Main();
s32 DWCUtil_SetState();

void DWCUtilMoveFailed_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        s32 t1 = DWCUtilChildSender_IsStopped(t0, -2);
        if (t1 != 0) {
            DWCUtilButtonBar_EnableInput();
            DWCUtil_SetState((u32)DWCUtilMoveFailed_Main);
        }
    }
}

#pragma thumb reset
