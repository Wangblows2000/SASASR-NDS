#include <nitro/types.h>

#pragma thumb on

extern u8 sResult_util_move_wait;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilChildSender_IsStopped(void);
void DWCUtilButtonBar_Close(void);
void DWCUtilFade_Start(s32 a, s32 b, s32 c, s32 d);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveWait_WaitFadeOut(void);

void DWCUtilMoveWait_StartFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (sResult_util_move_wait == 0 && !DWCUtilChildSender_IsStopped()) {
        return;
    }
    DWCUtilButtonBar_Close();
    if (sResult_util_move_wait == 0) {
        DWCUtilFade_Start(3, 1, 1, 8);
    }
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState(DWCUtilMoveWait_WaitFadeOut);
}

#pragma thumb reset
