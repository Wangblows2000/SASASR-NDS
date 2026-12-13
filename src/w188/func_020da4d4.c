#include <nitro/types.h>

typedef void (*PmCb_w188)(s32, void *, void *, u32);
s32 func_020da484(u32 reg, u32 val, u16 *data, PmCb_w188 cb, void *arg);

#pragma thumb on
s32 func_020da4d4(u32 mode, PmCb_w188 cb, void *arg) {
    u32 reg;
    switch (mode) {
    case 1:
        reg = 1;
        break;
    case 3:
        reg = 2;
        break;
    case 2:
        reg = 3;
        break;
    default:
        reg = 0;
        break;
    }
    if (reg != 0) {
        return func_020da484(reg, 0, NULL, cb, arg);
    }
    return 0xffff;
}
#pragma thumb reset
