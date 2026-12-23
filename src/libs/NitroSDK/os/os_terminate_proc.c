#include <nitro/types.h>
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

void OS_Terminate(void) {
    s32 t0 = *(u32 *)sExitCallback_os_terminate_proc;
    if (t0 != 0) {
        *(u32 *)sExitCallback_os_terminate_proc = 0;
        ((s32 (*)())t0)(*(u32 *)((u8 *)sExitCallback_os_terminate_proc + 0x4), 0, t0);
    }
    OSi_TerminateCore();
}

void OSi_TerminateCore(void) {
    OS_DisableInterrupts();
    for (;;) {
        OS_Halt();
    }
}
#pragma thumb reset

// asm: mcr p15 c7 wait-for-interrupt

asm void OS_Halt(void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c0, 4
    bx lr
}

