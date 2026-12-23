#include <nitro/types.h>

void PXI_SetFifoRecvCallback(u32 tag, void (*cb)(void));
BOOL IsCommandAvailable(void);
BOOL PXI_IsCallbackReady(u32 tag, u32 x);
void OS_SpinWaitSysCycles(u32 n);
void PxiFifoCallback_snd_command(void);

#pragma thumb on
void InitPXI_snd_command(void) {
    PXI_SetFifoRecvCallback(7, PxiFifoCallback_snd_command);
    if (!IsCommandAvailable()) {
        return;
    }
    while (!PXI_IsCallbackReady(7, 1)) {
        OS_SpinWaitSysCycles(50);
    }
}
#pragma thumb reset
