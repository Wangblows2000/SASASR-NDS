#include <nitro/types.h>

#pragma thumb on

void DC_InvalidateRange(void *p, u32 n);
BOOL PXI_IsCallbackReady(u32 id, u32 v);
void PXI_SetFifoRecvCallback(u32 id, void (*cb)(void));
s32 NVRAMm_ExecuteCommand(u32 cmd, u32 addr, u16 size, void *buf);
void WaitByLoop(s32 n);
void Callback_NVRAM(void);

BOOL readNvram(u32 addr, u32 size, void *buf) {
    DC_InvalidateRange(buf, size);
    while (!PXI_IsCallbackReady(4, 1)) {
    }
    PXI_SetFifoRecvCallback(4, Callback_NVRAM);
    for (;;) {
        if (NVRAMm_ExecuteCommand(1, addr, size, buf) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }
    DC_InvalidateRange(buf, size);
    return TRUE;
}

#pragma thumb reset
