#include <nitro/types.h>
#include <w48/gxdma.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void MIi_CheckDma0SourceAddress(u32 ch, u32 src, u32 size, u32 mode);
void MI_WaitDma(u32 ch);
void *OS_GetIrqFunction(u32 mask);
void OS_SetIrqFunction(u32 mask, void *handler);
void OS_EnableIrqMask(u32 mask);
void MIi_FIFOCallback(void);

void MI_SendGXCommandAsync(u32 ch, u32 src, u32 size, GxDmaCb_w48 cb, void *arg) {
    s32 e;
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    while (sDmaParams_mi_dma_gxcommand.busy) {
    }
    while (!(((*(vu32 *)0x04000600 & 0x07000000) >> 24) & 2)) {
    }
    sDmaParams_mi_dma_gxcommand.busy = TRUE;
    sDmaParams_mi_dma_gxcommand.ch = ch;
    sDmaParams_mi_dma_gxcommand.src = src;
    sDmaParams_mi_dma_gxcommand.size = size;
    sDmaParams_mi_dma_gxcommand.cb = cb;
    sDmaParams_mi_dma_gxcommand.arg = arg;
    MIi_CheckDma0SourceAddress(ch, src, size, 0);
    MI_WaitDma(ch);
    e = OS_DisableInterrupts();
    sDmaParams_mi_dma_gxcommand.fifoIrq = (*(vu32 *)0x04000600 & 0xc0000000) >> 30;
    sDmaParams_mi_dma_gxcommand.handler = OS_GetIrqFunction(0x200000);
    *(vu32 *)0x04000600 = (*(vu32 *)0x04000600 & 0x3fffffff) | 0x40000000;
    OS_SetIrqFunction(0x200000, MIi_FIFOCallback);
    OS_EnableIrqMask(0x200000);
    MIi_FIFOCallback();
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
