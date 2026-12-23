#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_dma_gxcommand.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

void MI_SendGXCommandAsync(u32 ch, u32 src, u32 size, GxDmaCb_w48 cb, void *arg) {
    s32 e;
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    while (sDmaParams_mi_dma_gxcommand.isBusy) {
    }
    while (!(((*(vu32 *)DSREG(0x04000600) & 0x07000000) >> 24) & 2)) {
    }
    sDmaParams_mi_dma_gxcommand.isBusy = TRUE;
    sDmaParams_mi_dma_gxcommand.dmaNo = ch;
    sDmaParams_mi_dma_gxcommand.src = src;
    sDmaParams_mi_dma_gxcommand.length = size;
    sDmaParams_mi_dma_gxcommand.callback = cb;
    sDmaParams_mi_dma_gxcommand.arg = arg;
    MIi_CheckDma0SourceAddress(ch, src, size, 0);
    MI_WaitDma(ch);
    e = OS_DisableInterrupts();
    sDmaParams_mi_dma_gxcommand.fifoCond = (*(vu32 *)DSREG(0x04000600) & 0xc0000000) >> 30;
    sDmaParams_mi_dma_gxcommand.fifoFunc = OS_GetIrqFunction(0x200000);
    *(vu32 *)DSREG(0x04000600) = (*(vu32 *)DSREG(0x04000600) & 0x3fffffff) | 0x40000000;
    OS_SetIrqFunction(0x200000, MIi_FIFOCallback);
    OS_EnableIrqMask(0x200000);
    MIi_FIFOCallback();
    OS_RestoreInterrupts(e);
}

void MIi_FIFOCallback(void) {
    u32 src;
    u32 n = sDmaParams_mi_dma_gxcommand.length;
    if (n == 0) {
        return;
    }
    if (n >= 0x1d8) {
        n = 0x1d8;
    }
    src = sDmaParams_mi_dma_gxcommand.src;
    sDmaParams_mi_dma_gxcommand.length -= n;
    sDmaParams_mi_dma_gxcommand.src = src + n;
    if (sDmaParams_mi_dma_gxcommand.length == 0) {
        OSi_EnterDmaCallback(sDmaParams_mi_dma_gxcommand.dmaNo, (u32)MIi_DMACallback, (u32)NULL);
        MIi_DmaSetParameters(sDmaParams_mi_dma_gxcommand.dmaNo, src, DSREG(0x04000400), 0xc4400000 | (n >> 2), 0);
        OS_ResetRequestIrqMask(0x200000);
    } else {
        MIi_DmaSetParameters(sDmaParams_mi_dma_gxcommand.dmaNo, src, DSREG(0x04000400), 0x84400000 | (n >> 2), 0);
        OS_ResetRequestIrqMask(0x200000);
    }
}

void MIi_DMACallback(void) {
    GxDmaCb_w48 cb;
    void *arg;
    OS_DisableIrqMask(0x200000);
    {
        u32 m = *(volatile u32 *)&sDmaParams_mi_dma_gxcommand.fifoCond;
        *(vu32 *)DSREG(0x04000600) = (*(vu32 *)DSREG(0x04000600) & 0x3fffffff) | (m << 30);
    }
    OS_SetIrqFunction(0x200000, sDmaParams_mi_dma_gxcommand.fifoFunc);
    sDmaParams_mi_dma_gxcommand.isBusy = FALSE;
    cb = sDmaParams_mi_dma_gxcommand.callback;
    arg = sDmaParams_mi_dma_gxcommand.arg;
    if (cb) {
        cb(arg);
    }
}

void MI_SendGXCommandAsyncFast(u32 ch, u32 src, u32 size, GxDmaCb_w48 cb, void *arg) {
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    while (sDmaParams_mi_dma_gxcommand.isBusy) {
    }
    sDmaParams_mi_dma_gxcommand.isBusy = TRUE;
    sDmaParams_mi_dma_gxcommand.dmaNo = ch;
    sDmaParams_mi_dma_gxcommand.callback = cb;
    sDmaParams_mi_dma_gxcommand.arg = arg;
    MIi_CheckAnotherAutoDMA(ch, 0x38000000);
    MIi_CheckDma0SourceAddress(ch, src, size, 0);
    MI_WaitDma(ch);
    OSi_EnterDmaCallback(ch, (u32)MIi_DMAFastCallback, (u32)NULL);
    MIi_DmaSetParameters(ch, src, DSREG(0x04000400), 0xfc400000 | (size >> 2), 0);
}

void MIi_DMAFastCallback(void) {
    *(u32 *)((u8 *)&sDmaParams_mi_dma_gxcommand) = 0;
    u32 t0 = *(u32 *)((u8 *)((u8 *)&sDmaParams_mi_dma_gxcommand) + 0x14);
    u32 t1 = *(u32 *)((u8 *)((u8 *)&sDmaParams_mi_dma_gxcommand) + 0x10);
    if (t1 != 0) {
        ((s32 (*)())t1)(t0, t1);
    }
}

#pragma thumb reset

