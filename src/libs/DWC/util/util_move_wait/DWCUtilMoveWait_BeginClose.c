/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sResult_util_move_wait[];
s32 DWCUtilChildSender_RequestStop();
s32 DWCUtilButtonBar_DisableInput();
s32 DWCUtilFade_StartTimer();
void DWCUtilMoveWait_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilMoveWait_BeginClose(void) {
    s32 t0 = *(u8 *)sResult_util_move_wait;
    if (t0 == 0) {
        DWCUtilChildSender_RequestStop(t0);
    }
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilMoveWait_StartFadeOut);
}

#pragma thumb reset
