/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilChildSender_IsStopped();
void DWCUtilMoveCancelled_Main();
s32 DWCUtil_SetState();

void DWCUtilMoveCancelled_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        s32 t1 = DWCUtilChildSender_IsStopped();
        if (t1 != 0) {
            DWCUtil_SetState((u32)DWCUtilMoveCancelled_Main);
        }
    }
}

#pragma thumb reset
