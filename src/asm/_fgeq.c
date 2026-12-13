// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>

asm void _fgeq(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    cmphs r3, r1, lsl #1
    blo @L20e7a1c
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movge r0, #1
    movlt r0, #0
    mrs r12, cpsr
    biclt r12, r12, #0x20000000
    orrge r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@L20e7a1c:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
}
