/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_IsOpen();
void DWCUtilRakuRakuPush1_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuPush1_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush1_BeginClose);
    }
}

#pragma thumb reset
