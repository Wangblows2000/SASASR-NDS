// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>

asm void _fleq(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    cmphs r3, r1, lsl #1
    blo @L20e7adc
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movle r0, #1
    movgt r0, #0
    mrs r12, cpsr
    orrgt r12, r12, #0x20000000
    bicgt r12, r12, #0x40000000
    bicle r12, r12, #0x20000000
    orrle r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@L20e7adc:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
}
