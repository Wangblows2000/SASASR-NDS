#include <nitro/types.h>

#pragma thumb on

void DWCi_StopLogin(s32 code, s32 err);
void DWCi_StopMatchingWithError(s32 code, s32 err);
void DWCi_SetError(s32 code, s32 err);
s32 DWC_GetState(void);

s32 DWCi_HandleQR2Error(s32 res) {
    s32 code;
    s32 err;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 6;
        err = -50;
        break;
    case 2:
        code = 6;
        err = -60;
        break;
    case 3:
        code = 6;
        err = -30;
        break;
    case 4:
        code = 6;
        err = -80;
        break;
    case 5:
        code = 6;
        err = -20;
        break;
    }
    switch (DWC_GetState()) {
    case 2:
        DWCi_StopLogin(code, err - 64000);
        break;
    case 4:
        DWCi_StopMatchingWithError(code, err - 84000);
        break;
    default:
        DWCi_SetError(code, err - 94000);
        break;
    }
    return res;
}

#pragma thumb reset
