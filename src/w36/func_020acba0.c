#include <nitro/types.h>

#pragma thumb on

u32 func_0209c198(void);
void func_020e2b5c(u32 seed);
s32 func_020e2b34(void);

u8 *func_020acba0(u8 *p) {
    s32 i;
    s32 acc;
    func_020e2b5c(func_0209c198());
    p[0] = func_020e2b34() % 0x5d + 0x21;
    acc = 0;
    for (i = 1; i < 0x20; i++) {
        s32 lt = p[i - 1] < p[0] ? 1 : 0;
        s32 big = p[0] < 0x4f ? 1 : 0;
        acc = (p[0] & 1) ^ (acc ^ ((i ^ p[i - 1]) & 1)) ^ big;
        acc ^= lt;
        p[i] = func_020e2b34() % 0x5d + 0x21;
        if ((acc != 0 && (p[i] & 1) == 0) || (acc == 0 && (p[i] & 1) == 1)) {
            p[i]++;
        }
    }
    return p;
}

#pragma thumb reset
