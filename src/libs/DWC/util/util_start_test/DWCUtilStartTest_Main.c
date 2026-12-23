/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilStartTest_unk_02087830();
s32 DWCUtilStartTest_unk_02087834();
s32 DWCUtilMessageBox_GetResult();
s32 DWCUtilSound_PlaySe();
s32 DWCUtilMessageBox_Close();
void DWCUtilStartTest_WaitMessageClosed();
s32 DWCUtil_SetState();

void DWCUtilStartTest_Main(void) {
    DWCUtilStartTest_unk_02087830();
    DWCUtilStartTest_unk_02087834();
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtilSound_PlaySe(6);
        DWCUtil_SetState((u32)DWCUtilStartTest_WaitMessageClosed);
    }
}

#pragma thumb reset
