/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OSi_RescheduleThread();
s32 OS_RestoreInterrupts();

void OS_RescheduleThread(void) {
    s32 t0 = OS_DisableInterrupts();
    OSi_RescheduleThread();
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
