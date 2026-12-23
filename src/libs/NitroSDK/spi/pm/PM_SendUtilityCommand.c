#include <nitro/types.h>

typedef void (*PmCb_w188)(s32, void *, void *, u32);
s32 PM_SendUtilityCommandAsync(u32 reg, u32 val, u16 *data, PmCb_w188 cb, void *arg);
void PMi_DummyCallback(s32 result, void *arg, void *st, u32 x);
void PMi_WaitBusy(void);

#pragma thumb on
s32 PM_SendUtilityCommand(u32 reg, u32 val, u16 *data) {
    s32 result;
    s32 r = PM_SendUtilityCommandAsync(reg, val, data, PMi_DummyCallback, &result);
    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return result;
}
#pragma thumb reset
