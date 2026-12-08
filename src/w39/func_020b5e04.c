#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121bbc;
extern u8 data_02121bbd[];

void *func_020b5490(void);

void func_020b5e04(s32 x) {
    u8 v;
    u8 n;
    func_020b5490();
    if (x & 2) {
        v = x >> 2;
    } else {
        v = (x >> 2) + 25;
    }
    n = data_02121bbc;
    data_02121bbd[n % 16] = v;
    if (n >= 16) {
        data_02121bbc = (n + 1) % 16 + 16;
    } else {
        data_02121bbc = n + 1;
    }
}

#pragma thumb reset
