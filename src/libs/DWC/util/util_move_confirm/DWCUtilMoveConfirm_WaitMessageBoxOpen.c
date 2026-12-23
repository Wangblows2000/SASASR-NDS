/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_GetResult();
void DWCUtilMoveConfirm_Main();
s32 DWCUtil_SetState();

void DWCUtilMoveConfirm_WaitMessageBoxOpen(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 != -2) {
        DWCUtil_SetState((u32)DWCUtilMoveConfirm_Main, -2);
    }
}

#pragma thumb reset
