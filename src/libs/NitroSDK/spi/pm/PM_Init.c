#include <nitro/types.h>
#include <w188/pm.h>

void PXI_Init(void);
BOOL PXI_IsCallbackReady(u32 tag, u32 flag);
void PXI_SetFifoRecvCallback(u32 tag, void (*cb)(u32, u32, BOOL));
void PMi_CommonCallback(u32 tag, u32 data, BOOL err);
void WaitByLoop(s32 n);

#pragma thumb on
void PM_Init(void) {
    u32 v;
    if (sWork_pm.init) {
        return;
    }
    sWork_pm.init = 1;
    sWork_pm.busy = 0;
    sWork_pm.cb = NULL;
    PXI_Init();
    while (!PXI_IsCallbackReady(8, 1)) {
        WaitByLoop(100);
    }
    PXI_SetFifoRecvCallback(8, PMi_CommonCallback);
    v = *(volatile u32 *)0x02fffc3c;
    sWork_pm.onTime = v;
    sWork_pm.offTime = v;
}
#pragma thumb reset
