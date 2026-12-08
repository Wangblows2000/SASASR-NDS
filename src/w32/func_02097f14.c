#include <nitro/types.h>

#pragma thumb on

void func_02093f80(s32 code, s32 err);

s32 func_02097f14(s32 res) {
    s32 code;
    s32 err;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 9;
        err = -1;
        break;
    case 2:
    case 5:
        code = 0;
        err = 0;
        res = 0;
        break;
    case 3:
        code = 6;
        err = -10;
        break;
    case 4:
        code = 6;
        err = -30;
        break;
    case 6:
        code = 6;
        err = -70;
        break;
    case 7:
        code = 6;
        err = -80;
        break;
    }
    if (code != 0) {
        func_02093f80(code, err - 87000);
    }
    return res;
}

#pragma thumb reset
