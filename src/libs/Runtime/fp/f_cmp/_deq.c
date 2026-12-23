// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>

asm void _deq(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @L20e7924
    cmn r12, r3, lsl #1
    bhs @L20e7938
@L20e78d0:
    orrs r12, r3, r1
    bmi @L20e7900
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #1
    movne r0, #0
    bx lr
@L20e78ec:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@L20e7900:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #1
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #1
    movne r0, #0
    bx lr
@L20e7924:
    bne @L20e78ec
    cmp r0, #0
    bhi @L20e78ec
    cmn r12, r3, lsl #1
    blo @L20e78d0
@L20e7938:
    bne @L20e78ec
    cmp r2, #0
    bhi @L20e78ec
    b @L20e78d0
}
