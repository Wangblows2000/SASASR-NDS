#include <nitro/types.h>
#include <w24/mod2.h>

#pragma thumb on

void MI_CpuFill8(void *p, u32 v, u32 n);
void OS_InitMutex(void *p);
void DWCi_Netcheck_StartThread(void);

s32 DWC_Netcheck_Create(W24Cfg *cfg) {
    W24AllocFn alloc = cfg->alloc;
    if (sNetcheck_dwc_netcheck.ctx != NULL) {
        return 4;
    }
    sNetcheck_dwc_netcheck.ctx = alloc(0, 0x11f4);
    if (sNetcheck_dwc_netcheck.ctx == NULL) {
        return 4;
    }
    MI_CpuFill8(sNetcheck_dwc_netcheck.ctx, 0, 0x11f4);
    *(u32 *)(sNetcheck_dwc_netcheck.ctx + 0x1004) = 0xfffe7961;
    *(W24Cfg *)(sNetcheck_dwc_netcheck.ctx + 0x1108) = *cfg;
    if (sNetcheck_dwc_netcheck.obj != NULL) {
        return 4;
    }
    sNetcheck_dwc_netcheck.obj = alloc(0, 0x1c50);
    if (sNetcheck_dwc_netcheck.obj == NULL) {
        return 4;
    }
    sNetcheck_dwc_netcheck.f14 = 0;
    OS_InitMutex(sNetcheck_dwc_netcheck.ctx + 0x11dc);
    DWCi_Netcheck_StartThread();
    return 0;
}

#pragma thumb reset
