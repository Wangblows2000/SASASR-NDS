/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_IsOpen();
s32 DWCUtilButtonBar_EnableInput();
s32 DWCUtilScrollBar_Enable();
void DWCUtilApList_Main();
s32 DWCUtil_SetState();

void DWCUtilApList_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtilButtonBar_EnableInput();
        DWCUtilScrollBar_Enable();
        DWCUtil_SetState((u32)DWCUtilApList_Main);
    }
}

#pragma thumb reset
