// cc: 2.0/sp2p3
#include <nitro/types.h>

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void OS_SleepThread(void *queue);

extern u32 OS_IRQTable[];
extern u8 OSi_IrqThreadQueue[];

#define IRQCHECK_W48 (*(vu32 *)((u32)OS_IRQTable + 0x3ff8))

void OS_WaitIrq(BOOL clear, u32 mask) {
    s32 e = OS_DisableInterrupts();
    if (clear) {
        IRQCHECK_W48 &= ~mask;
    }
    OS_RestoreInterrupts(e);
    while (!(mask & IRQCHECK_W48)) {
        OS_SleepThread(OSi_IrqThreadQueue);
    }
}
