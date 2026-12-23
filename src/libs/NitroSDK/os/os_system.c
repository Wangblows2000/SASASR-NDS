#include <nitro/types.h>
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_irqHandler.h"
#include "libs/NitroSDK/os/os_spinLock.h"

// asm: mrs/msr cpsr irq enable

asm u32 OS_EnableInterrupts(void) {
    mrs r0, cpsr
    bic r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}

// asm: mrs/msr cpsr irq disable

asm u32 OS_DisableInterrupts(void) {
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}

// asm: mrs/msr cpsr irq restore

asm u32 OS_RestoreInterrupts(u32 state) {
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
}

// asm: mrs/msr cpsr irq+fiq disable

asm u32 OS_DisableInterrupts_IrqAndFiq(void) {
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
}

// asm: mrs/msr cpsr irq+fiq restore

asm u32 OS_RestoreInterrupts_IrqAndFiq(u32 state) {
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
}

// asm: mrs cpsr read irq bit

asm u32 OS_GetCpsrIrq(void) {
    mrs r0, cpsr
    and r0, r0, #0x80
    bx lr
}

// asm: mrs cpsr read processor mode

asm u32 OS_GetProcMode(void) {
    mrs r0, cpsr
    and r0, r0, #0x1f
    bx lr
}

// asm: hand-written subs/bhs spin-wait loop

asm void OS_SpinWait(u32 n) {
@loop:
    subs r0, r0, #4
    bhs @loop
    bx lr
}

#pragma thumb on

void OS_SpinWaitSysCycles(s32 p0) {
    if ((u32)((s32)p0 << 1) > (u32)0x10) {
        OS_SpinWait((((s32)p0 << 1) - 0x10));
    }
}

void OS_WaitVBlankIntr(void) {
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}

#pragma thumb reset

