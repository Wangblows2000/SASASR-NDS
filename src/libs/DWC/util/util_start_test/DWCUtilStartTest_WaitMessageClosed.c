/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_IsOpen();
s32 DWCUtilFade_Start();
void DWCUtilStartTest_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilStartTest_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtilFade_Start(3, 0, 0x14, 8);
        DWCUtil_SetState((u32)DWCUtilStartTest_WaitFadeOut);
    }
}

#pragma thumb reset
