/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_GetResult();
s32 DWCUtilSound_PlaySe();
s32 DWCUtilMessageBox_Close();
void DWCUtilEditAddr_WaitMessageClosed();
s32 DWCUtil_SetState();

void DWCUtilEditAddr_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilEditAddr_WaitMessageClosed);
    }
}

#pragma thumb reset
