#include <nitro/types.h>

#pragma thumb on

void func_02093f80(s32 code, s32 err);

s32 func_02097d54(s32 res) {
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
        code = 9;
        err = -2;
        break;
    case 3:
        code = 6;
        err = -10;
        break;
    case 4:
        code = 6;
        err = -20;
        break;
    }
    func_02093f80(code, err - 81000);
    return res;
}

#pragma thumb reset
