#include <nitro/types.h>

s32 PMi_ForceToPowerOff(void);
void OS_SpinWaitSysCycles(u32 cycles);
u32 OS_DisableInterrupts(void);
void MI_StopAllDma(void);
void OS_Halt(void);

#pragma thumb on
void PM_ForceToPowerOff(void) {
    while (PMi_ForceToPowerOff() != 0) {
        OS_SpinWaitSysCycles(0x51d23);
    }
    OS_DisableInterrupts();
    MI_StopAllDma();
    for (;;) {
        OS_Halt();
    }
}
#pragma thumb reset
