/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

extern u8 OSi_IrqThreadQueue[];
s32 OS_SleepThread();

void OS_WaitAnyIrq(void) {
    OS_SleepThread(OSi_IrqThreadQueue);
}
