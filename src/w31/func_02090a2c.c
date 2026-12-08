#include <nitro/types.h>

#pragma thumb on

void func_020909c0(s32, s32);

s32 func_02090a2c(s32 code) {
    s32 err;
    s32 sub;
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        err = 9;
        sub = -1;
        break;
    case 2:
        err = 9;
        sub = -2;
        break;
    case 3:
        err = 6;
        sub = -10;
        break;
    case 4:
        err = 6;
        sub = -20;
        break;
    }
    func_020909c0(err, sub - 61000);
    return code;
}

#pragma thumb reset
