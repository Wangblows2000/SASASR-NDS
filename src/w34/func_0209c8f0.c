#include <nitro/types.h>

#pragma thumb on

u32 func_0209c198(void);
void func_0209c228(u32 seed);
s32 func_0209c244(s32 lo, s32 hi);

void func_0209c8f0(u8 *buf, u32 n) {
    u32 i;
    func_0209c228(func_0209c198());
    for (i = 0; i < n; i++) {
        buf[i] = func_0209c244(0, 0xff) + 1;
    }
}

#pragma thumb reset
