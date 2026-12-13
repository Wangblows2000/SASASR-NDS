#include <nitro/types.h>

extern u32 data_0212b744;

#pragma thumb on

s32 func_020ddc5c(void *p, u32 code) {
    s32 ret = 0x102;
    if (code != 8 && !(code >= 9 && code < 13)) {
        if (data_0212b744 == 0) {
            data_0212b744 = 1;
        }
        ret = 5;
    }
    return ret;
}

#pragma thumb reset
