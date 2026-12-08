#include <nitro/types.h>

#pragma thumb on

extern u32 data_021136cc;
s32 func_020b851c(void);
s32 func_020b8e14(void);

BOOL func_0206e88c(void) {
    s32 r;
    if (data_021136cc == 0) {
        return TRUE;
    }
    if (func_020b851c() != 0) {
        return FALSE;
    }
    r = func_020b8e14();
    if (r == 0 || r == -0x27) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
