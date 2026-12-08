#include <nitro/types.h>

#pragma thumb on

void func_020909c0(s32 code, s32 err);
void func_02093f80(s32 code, s32 err);
void func_02075758(s32 code, s32 err);
s32 func_020918f8(void);

s32 func_02097e10(s32 res) {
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
    switch (func_020918f8()) {
    case 2:
        func_020909c0(code, err - 64000);
        break;
    case 4:
        func_02093f80(code, err - 84000);
        break;
    default:
        func_02075758(code, err - 94000);
        break;
    }
    return res;
}

#pragma thumb reset
