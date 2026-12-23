#include <nitro/types.h>
#include <w188/tp.h>

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
s32 PXI_SendWordByFifo(u32 tag, u32 data, BOOL flag);

#pragma thumb on
void TP_RequestAutoSamplingStopAsync(void) {
    u32 e = OS_DisableInterrupts();
    BOOL ok = FALSE;

    if (PXI_SendWordByFifo(6, 0x03000200, 0) >= 0) {
        ok = TRUE;
    }
    if (!ok) {
        OS_RestoreInterrupts(e);
        sWork_tp.err |= 4;
        if (sWork_tp.cb != NULL) {
            sWork_tp.cb(2, 4, 0);
        }
        return;
    }
    sWork_tp.busy |= 4;
    sWork_tp.err &= (u16)~4;
    OS_RestoreInterrupts(e);
}
#pragma thumb reset
