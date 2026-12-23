// asm: OS_LoadContext-style: msr SPSR, ldmia ^, subs pc,lr
#include <nitro/types.h>

void CPi_RestoreContext(void *cp);

asm void OS_LoadContext(void *ctx) {
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48
    ldr r1, =CPi_RestoreContext
    blx r1
    ldmfd sp!, {r0, lr}
    mrs r1, CPSR
    bic r1, r1, #0x1f
    orr r1, r1, #0xd3
    msr CPSR_c, r1
    ldr r1, [r0], #4
    msr SPSR_fsxc, r1
    ldr sp, [r0, #0x40]
    ldr lr, [r0, #0x3c]
    ldmia r0, {r0-r14}^
    nop
    subs pc, lr, #4
}
