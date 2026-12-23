#include <nitro/types.h>
#include <w188/tp.h>

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
s32 PXI_SendWordByFifo(u32 tag, u32 data, BOOL flag);

#pragma thumb on
static inline BOOL Start_020d9e90(u16 vcount, u8 freq) {
    if (PXI_SendWordByFifo(6, 0x02000100 | freq, 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(6, 0x01010000 | vcount, 0) < 0) {
        return FALSE;
    }
    return TRUE;
}

void TP_RequestAutoSamplingStartAsync(u16 vcount, u16 freq, W188TpSample *buf, u16 n) {
    u8 ok;
    u32 e;
    u32 i;

    sWork_tp.buf = buf;
    sWork_tp.idx = 0;
    sWork_tp.freq = freq;
    sWork_tp.n = n;
    for (i = 0; i < n; i++) {
        sWork_tp.buf[i].touch = 0;
    }
    e = OS_DisableInterrupts();
    ok = Start_020d9e90(vcount, (u8)freq);
    if (!ok) {
        OS_RestoreInterrupts(e);
        sWork_tp.err |= 2;
        if (sWork_tp.cb != NULL) {
            sWork_tp.cb(1, 4, 0);
        }
        return;
    }
    sWork_tp.busy |= 2;
    sWork_tp.err &= (u16)~2;
    OS_RestoreInterrupts(e);
}
#pragma thumb reset
