/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_IsOpen();
s32 DWCUtilButtonBar_EnableInput();
void DWCUtilConnection_Main();
s32 DWCUtil_SetState();

void DWCUtilConnection_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtilButtonBar_EnableInput();
        DWCUtil_SetState((u32)DWCUtilConnection_Main);
    }
}

#pragma thumb reset
