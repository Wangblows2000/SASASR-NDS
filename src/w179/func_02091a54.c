#include <nitro/types.h>

#pragma thumb on

extern void *data_0212047c[];

s32 func_02091a54(void) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (data_0212047c[i] == 0) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
