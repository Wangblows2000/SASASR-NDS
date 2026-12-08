#include <nitro/types.h>

#pragma thumb on

s32 func_020b851c(void);
s32 func_020b8e14(void);

u32 func_02070f78(void) {
    s32 r;
    if (func_020b851c() != 0) {
        return 0xb;
    }
    r = func_020b8e14();
    if (r == 0 || r == -0x27) {
        return 9;
    }
    return 0xb;
}

#pragma thumb reset
