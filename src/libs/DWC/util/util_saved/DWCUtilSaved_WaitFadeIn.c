/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilMessageBox_Open();
void DWCUtilSaved_Main();
s32 DWCUtil_SetState();

void DWCUtilSaved_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtilMessageBox_Open(0x44, 5, 1, -1, 0);
            DWCUtil_SetState((u32)DWCUtilSaved_Main);
        }
    }
}

#pragma thumb reset
