// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>

asm void _feq(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    blo @L20e7ba4
    cmp r3, r1, lsl #1
    blo @L20e7ba4
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #1
    bne @L20e7b84
    mrs r12, cpsr
    orr r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@L20e7b84:
    cmp r0, r1
    moveq r0, #1
    movne r0, #0
    mrs r12, cpsr
    orreq r12, r12, #0x40000000
    bicne r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@L20e7ba4:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
}
