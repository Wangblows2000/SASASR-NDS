#include <nitro/types.h>
#include <w48/gxdma.h>

#pragma thumb on

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void OSi_EnterDmaCallback(u32 ch, void (*cb)(void), void *arg);
void OS_ResetRequestIrqMask(u32 mask);
void MIi_DMACallback(void);

void MIi_FIFOCallback(void) {
    u32 src;
    u32 n = sDmaParams_mi_dma_gxcommand.size;
    if (n == 0) {
        return;
    }
    if (n >= 0x1d8) {
        n = 0x1d8;
    }
    src = sDmaParams_mi_dma_gxcommand.src;
    sDmaParams_mi_dma_gxcommand.size -= n;
    sDmaParams_mi_dma_gxcommand.src = src + n;
    if (sDmaParams_mi_dma_gxcommand.size == 0) {
        OSi_EnterDmaCallback(sDmaParams_mi_dma_gxcommand.ch, MIi_DMACallback, NULL);
        MIi_DmaSetParameters(sDmaParams_mi_dma_gxcommand.ch, src, 0x04000400, 0xc4400000 | (n >> 2), 0);
        OS_ResetRequestIrqMask(0x200000);
    } else {
        MIi_DmaSetParameters(sDmaParams_mi_dma_gxcommand.ch, src, 0x04000400, 0x84400000 | (n >> 2), 0);
        OS_ResetRequestIrqMask(0x200000);
    }
}

#pragma thumb reset
