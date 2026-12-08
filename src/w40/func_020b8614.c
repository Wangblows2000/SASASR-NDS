#include <nitro/types.h>

extern u32 data_02121e48[2];
extern u32 data_02121de4;
void *func_020b8658(void);

#pragma thumb on

s32 func_020b8614(u32 a, u32 b) {
    if (func_020b8658() == NULL) {
        return -39;
    }
    data_02121e48[0] = a;
    if (a == 0) {
        data_02121de4 &= ~2;
        data_02121e48[1] = 0;
    } else {
        data_02121de4 |= 2;
        data_02121e48[1] = b;
    }
    return 0;
}

#pragma thumb reset
