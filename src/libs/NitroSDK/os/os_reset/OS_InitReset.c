#include <nitro/types.h>

extern u16 OSi_IsInitReset;
void PXI_Init(void);
BOOL PXI_IsCallbackReady(u32 tag, BOOL flag);
void PXI_SetFifoRecvCallback(u32 tag, void (*cb)(u32, u32, BOOL));
void OSi_CommonCallback(u32 tag, u32 data, BOOL err);

void OS_InitReset(void) {
    if (OSi_IsInitReset) {
        return;
    }
    OSi_IsInitReset = 1;
    PXI_Init();
    while (!PXI_IsCallbackReady(0xc, TRUE)) {
    }
    PXI_SetFifoRecvCallback(0xc, OSi_CommonCallback);
}
