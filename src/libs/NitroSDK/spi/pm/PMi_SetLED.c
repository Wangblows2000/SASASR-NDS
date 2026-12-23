#include <nitro/types.h>

typedef void (*PmCb_w188)(s32, void *, void *, u32);
s32 PMi_SetLEDAsync(u32 mode, PmCb_w188 cb, void *arg);
void PMi_DummyCallback(s32 result, void *arg, void *st, u32 x);
void PMi_WaitBusy(void);

#pragma thumb on
s32 PMi_SetLED(u32 mode) {
    s32 result;
    s32 r = PMi_SetLEDAsync(mode, PMi_DummyCallback, &result);
    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return result;
}
#pragma thumb reset
