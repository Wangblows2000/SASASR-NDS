#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

s32 func_020d43a8(u32 a, u32 b, u16 c, u16 d, u16 e);
void func_020d3688(void *arg);

s32 func_020d43d8(u32 a, u32 b_, u32 c_) {
    u16 b = b_;
    u16 c = c_;
    s32 r;
    if (*(u16 *)(data_021295f0.work + 0x528) == 0 || *(u16 *)(data_021295f0.work + 0x526) == 1) {
        return 1;
    }
    switch (*(u16 *)(data_021295f0.work + 0x524)) {
    case 1:
        r = func_020d43a8(*(u32 *)(data_021295f0.work + 0x508), a, b,
                          *(u16 *)(data_021295f0.work + 0x52c) == 0 ? 1000 : 0, c);
        if (r == 2) {
            data_021295f0.work[0x50c] = 1;
        }
        if (r == 2) {
            return 0;
        }
        return r;
    case 2:
        r = func_020d43a8((u32)func_020d3688, a, b, 0, c);
        if (r == 2) {
            data_021295f0.work[0x50c] = 1;
        }
        if (r == 2) {
            return 0;
        }
        return r;
    }
    return 1;
}

#pragma thumb reset
