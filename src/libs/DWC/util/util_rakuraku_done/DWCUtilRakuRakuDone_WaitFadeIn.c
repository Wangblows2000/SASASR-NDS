/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
void DWCUtilRakuRakuDone_Main();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuDone_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilRakuRakuDone_Main);
    }
}

#pragma thumb reset
