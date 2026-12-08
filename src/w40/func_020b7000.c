#include <nitro/types.h>

extern u8 data_02121c14[];
s32 func_020d712c(void *list, void *p, s32 flag);
void func_020b6fd8(void *p);

#pragma thumb on

s32 func_020b7000(void *list, s8 *p) {
    s32 r = func_020d712c(list, p, (p == NULL || (p[0xd] & 1)) ? 1 : 0);
    if (r == 0) {
        func_020b6fd8(p);
    }
    if (r != 0) {
        return 0;
    }
    return -42;
}

#pragma thumb reset
