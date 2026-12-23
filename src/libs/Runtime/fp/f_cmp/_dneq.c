// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>

asm void _dneq(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @L20e79b0
    cmn r12, r3, lsl #1
    bhs @L20e79c4
@L20e795c:
    orrs r12, r3, r1
    bmi @L20e798c
    cmp r1, r3
    cmpeq r0, r2
    movne r0, #1
    moveq r0, #0
    bx lr
@L20e7978:
    mov r0, #1
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@L20e798c:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movne r0, #1
    moveq r0, #0
    bx lr
@L20e79b0:
    bne @L20e7978
    cmp r0, #0
    bhi @L20e7978
    cmn r12, r3, lsl #1
    blo @L20e795c
@L20e79c4:
    bne @L20e7978
    cmp r2, #0
    bhi @L20e7978
    b @L20e795c
}
