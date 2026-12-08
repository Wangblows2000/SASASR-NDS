#include <nitro/types.h>

#pragma thumb on

void func_0208fc00(s32, s32);

s32 func_020902a8(s32 code) {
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
    func_0208fc00(err, sub - 71000);
    return code;
}

#pragma thumb reset
