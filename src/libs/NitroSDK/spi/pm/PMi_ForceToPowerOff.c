#include <nitro/types.h>

typedef void (*PmCb_w188)(s32, void *, void *, u32);
s32 PM_ForceToPowerOffAsync(PmCb_w188 cb, void *arg);
void PMi_DummyCallback(s32 result, void *arg, void *st, u32 x);
void PMi_WaitBusy(void);
extern u32 sWaitBusyFlags_pm;

#pragma thumb on
s32 PMi_ForceToPowerOff(void) {
    s32 result;
    s32 r = PM_ForceToPowerOffAsync(PMi_DummyCallback, &result);
    if (r != 0) {
        return r;
    }
    sWaitBusyFlags_pm = 0xc;
    PMi_WaitBusy();
    sWaitBusyFlags_pm = 2;
    return result;
}
#pragma thumb reset
