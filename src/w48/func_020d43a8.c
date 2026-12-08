#include <nitro/types.h>

#pragma thumb on

s32 func_020df19c(u32 a, u32 b, u32 c, u32 d, u16 e, u32 f, u32 g);
void func_020d44fc(u32 a, s32 b);

s32 func_020d43a8(u32 a, u32 b, u32 c, u32 unused, u16 d) {
    s32 r = func_020df19c(a, 0, b, c, d, 1, 3);
    func_020d44fc(0xf, r);
    return r;
}

#pragma thumb reset
