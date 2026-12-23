#include <nitro/types.h>

#pragma thumb on

void DWCi_StopMatchingWithError(s32 code, s32 err);

s32 DWCi_HandleSBError(s32 res) {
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
        err = -30;
        break;
    case 3:
        code = 6;
        err = -20;
        break;
    case 4:
        code = 6;
        err = -40;
        break;
    case 5:
        code = 9;
        err = -1;
        break;
    case 6:
        code = 9;
        err = -2;
        break;
    }
    DWCi_StopMatchingWithError(code, err - 85000);
    return res;
}

#pragma thumb reset
