#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

void DWCi_StopMatchingWithError(s32 code, s32 err);

s32 DWCi_HandleNNResult(s32 res) {
    s32 code;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        code = 6;
        break;
    }
    if (code != 0) {
        DWCi_StopMatchingWithError(code, -0x14ff9);
    }
    return res;
}

#pragma thumb reset
