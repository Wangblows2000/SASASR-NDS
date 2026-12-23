/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_IsOpen();
void DWCUtilRakuRakuStart_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuStart_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_BeginClose);
    }
}

#pragma thumb reset
