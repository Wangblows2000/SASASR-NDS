#include <nitro/types.h>

typedef void (*PmCb_w188)(s32, void *, void *, u32);
s32 PM_SendUtilityCommandAsync(u32 reg, u32 val, u16 *data, PmCb_w188 cb, void *arg);

#pragma thumb on
s32 PM_SetBackLightAsync(u32 a, u32 b, PmCb_w188 cb, void *arg) {
    u32 reg = 0;
    if (a == 0) {
        if (b == 1) {
            reg = 6;
        }
        if (b == 0) {
            reg = 7;
        }
    } else if (a == 1) {
        if (b == 1) {
            reg = 4;
        }
        if (b == 0) {
            reg = 5;
        }
    } else if (a == 2) {
        if (b == 1) {
            reg = 8;
        }
        if (b == 0) {
            reg = 9;
        }
    }
    if (reg != 0) {
        return PM_SendUtilityCommandAsync(reg, 0, NULL, cb, arg);
    }
    return 0xffff;
}
#pragma thumb reset
