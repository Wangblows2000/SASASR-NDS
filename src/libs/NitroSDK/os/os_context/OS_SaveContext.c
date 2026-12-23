// asm: OS_SaveContext-style: mrs/msr, stmia {r0-r14}
#include <nitro/types.h>

void CP_SaveContext(void *cp);

asm BOOL OS_SaveContext(void *ctx) {
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48
    ldr r1, =CP_SaveContext
    blx r1
    ldmfd sp!, {r0, lr}
    add r1, r0, #0
    mrs r2, CPSR
    str r2, [r1], #4
    mov r0, #0xd3
    msr CPSR_c, r0
    str sp, [r1, #0x40]
    msr CPSR_c, r2
    mov r0, #1
    stmia r1, {r0-r14}
    add r0, pc, #8
    str r0, [r1, #0x3c]
    mov r0, #0
    bx lr
}
