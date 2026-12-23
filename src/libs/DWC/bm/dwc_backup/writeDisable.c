#include <nitro/types.h>

#pragma thumb on

BOOL PXI_IsCallbackReady(u32 id, u32 v);
void PXI_SetFifoRecvCallback(u32 id, void (*cb)(void));
s32 NVRAMm_ExecuteCommand(u32 cmd, u32 addr, u32 size, void *buf);
void WaitByLoop(s32 n);
void Callback_NVRAM(void);

BOOL writeDisable(void) {
    while (!PXI_IsCallbackReady(4, 1)) {
    }
    PXI_SetFifoRecvCallback(4, Callback_NVRAM);
    for (;;) {
        if (NVRAMm_ExecuteCommand(7, 0, 0, 0) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }
    return TRUE;
}

#pragma thumb reset
