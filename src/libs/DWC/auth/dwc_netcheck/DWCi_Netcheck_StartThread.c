#include <nitro/types.h>
#include <w24/mod2.h>

#pragma thumb on

BOOL OS_IsThreadTerminated(void *p);
void OS_CreateThread(void *t, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void OS_WakeupThreadDirect(void *t);
void DWCi_Netcheck_Thread(void *arg);

void DWCi_Netcheck_StartThread(void) {
    if (*(u32 *)(sNetcheck_dwc_netcheck.ctx + 0x1188) == 0 || OS_IsThreadTerminated(sNetcheck_dwc_netcheck.ctx + 0x111c)) {
        u8 *c = sNetcheck_dwc_netcheck.ctx;
        OS_CreateThread(c + 0x111c, DWCi_Netcheck_Thread, c, c + 0x1000, 0x1000, 0x10);
        OS_WakeupThreadDirect(sNetcheck_dwc_netcheck.ctx + 0x111c);
    }
}

#pragma thumb reset
