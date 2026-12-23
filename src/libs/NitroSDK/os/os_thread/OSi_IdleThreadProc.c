#include <nitro/types.h>
void OS_EnableInterrupts(void);
void OS_Halt(void);
#pragma thumb on
void OSi_IdleThreadProc(void) {
    OS_EnableInterrupts();
    for (;;)
        OS_Halt();
}
#pragma thumb reset
