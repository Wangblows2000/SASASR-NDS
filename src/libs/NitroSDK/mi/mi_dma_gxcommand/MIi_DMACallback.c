#include <nitro/types.h>
#include <w48/gxdma.h>

#pragma thumb on

void OS_DisableIrqMask(u32 mask);
void OS_SetIrqFunction(u32 mask, void *handler);


void MIi_DMACallback(void) {
    GxDmaCb_w48 cb;
    void *arg;
    OS_DisableIrqMask(0x200000);
    {
        u32 m = *(volatile u32 *)&sDmaParams_mi_dma_gxcommand.fifoIrq;
        *(vu32 *)0x04000600 = (*(vu32 *)0x04000600 & 0x3fffffff) | (m << 30);
    }
    OS_SetIrqFunction(0x200000, sDmaParams_mi_dma_gxcommand.handler);
    sDmaParams_mi_dma_gxcommand.busy = FALSE;
    cb = sDmaParams_mi_dma_gxcommand.cb;
    arg = sDmaParams_mi_dma_gxcommand.arg;
    if (cb) {
        cb(arg);
    }
}

#pragma thumb reset
