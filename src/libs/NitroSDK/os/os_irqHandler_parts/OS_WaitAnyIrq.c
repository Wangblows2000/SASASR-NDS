#include <nitro/types.h>
#include "libs/NitroSDK/os/os_irqHandler.h"
#include "libs/NitroSDK/os/os_thread.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

void OS_WaitAnyIrq(void) {
    OS_SleepThread((s32)OSi_IrqThreadQueue);
}
