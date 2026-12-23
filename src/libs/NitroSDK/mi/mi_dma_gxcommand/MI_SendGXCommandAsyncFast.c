#include <nitro/types.h>
#include <w48/gxdma.h>

#pragma thumb on

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void MIi_CheckAnotherAutoDMA(u32 ch, u32 mode);
void MIi_CheckDma0SourceAddress(u32 ch, u32 src, u32 size, u32 mode);
void MI_WaitDma(u32 ch);
void OSi_EnterDmaCallback(u32 ch, void (*cb)(void), void *arg);
void MIi_DMAFastCallback(void);

void MI_SendGXCommandAsyncFast(u32 ch, u32 src, u32 size, GxDmaCb_w48 cb, void *arg) {
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    while (sDmaParams_mi_dma_gxcommand.busy) {
    }
    sDmaParams_mi_dma_gxcommand.busy = TRUE;
    sDmaParams_mi_dma_gxcommand.ch = ch;
    sDmaParams_mi_dma_gxcommand.cb = cb;
    sDmaParams_mi_dma_gxcommand.arg = arg;
    MIi_CheckAnotherAutoDMA(ch, 0x38000000);
    MIi_CheckDma0SourceAddress(ch, src, size, 0);
    MI_WaitDma(ch);
    OSi_EnterDmaCallback(ch, MIi_DMAFastCallback, NULL);
    MIi_DmaSetParameters(ch, src, 0x04000400, 0xfc400000 | (size >> 2), 0);
}

#pragma thumb reset
