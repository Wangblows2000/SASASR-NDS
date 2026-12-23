#include <nitro/types.h>

u32 OS_DisableInterrupts(void);
void OS_Halt(void);

#pragma thumb on
void OSi_TerminateCore(void) {
    OS_DisableInterrupts();
    for (;;) {
        OS_Halt();
    }
}
#pragma thumb reset
