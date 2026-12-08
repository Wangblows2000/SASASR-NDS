#include <nitro/types.h>

#pragma thumb on

u32 func_0206f250(void);
s32 func_0206f960(void);

s32 func_0206eec0(void) {
    u32 st = func_0206f250();
    if (st <= 1) {
        return 0;
    }
    if (st < 7) {
        return 1;
    }
    if (st == 9) {
        return 4;
    }
    if (st < 10) {
        return 2;
    }
    if (st == 11) {
        return 4;
    }
    if (st < 0x10) {
        return 3;
    }
    if (st == 0x10) {
        return 5;
    }
    if (st == 0x11) {
        return 4;
    }
    return func_0206f960();
}

#pragma thumb reset
