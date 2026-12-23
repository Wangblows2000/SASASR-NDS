/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilButtonBar_Close();
s32 DWCUtilFade_Start();
void DWCUtilApSearch_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilApSearch_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilApSearch_WaitFadeOut);
    }
}

#pragma thumb reset
