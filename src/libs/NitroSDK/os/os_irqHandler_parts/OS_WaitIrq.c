// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/NitroSDK/os/os_irqHandler.h"
#include "engine/Graphics/Display.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

#define IRQCHECK_W48 (*(vu32 *)((u32)OS_IRQTable + 0x3ff8))

void OS_WaitIrq(BOOL clear, u32 mask) {
    s32 e = OS_DisableInterrupts();
    if (clear) {
        IRQCHECK_W48 &= ~mask;
    }
    OS_RestoreInterrupts(e);
    while (!(mask & IRQCHECK_W48)) {
        OS_SleepThread((s32)OSi_IrqThreadQueue);
    }
}
