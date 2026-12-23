#include <nitro/types.h>

#pragma thumb on

extern u8 sIsAccepted_util_move_warning;
s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveWarning_BeginClose(void);

void DWCUtilMoveWarning_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        sIsAccepted_util_move_warning = 1;
        break;
    default:
        return;
    }
    DWCUtil_SetState(DWCUtilMoveWarning_BeginClose);
}

#pragma thumb reset
