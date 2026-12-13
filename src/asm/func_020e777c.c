// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>

asm void func_020e777c(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @L20e77fc
    cmn r12, r3, lsl #1
    bhs @L20e7810
@L20e7790:
    orrs r12, r3, r1
    bmi @L20e77c4
    cmp r1, r3
    cmpeq r0, r2
    movls r0, #1
    movhi r0, #0
    bx lr
@L20e77ac:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@L20e77c4:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #1
    bne @L20e77e8
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    orr r12, r12, #0x40000000
    msr cpsr_f, r12
    bxeq lr
@L20e77e8:
    cmp r3, r1
    cmpeq r2, r0
    movls r0, #1
    movhi r0, #0
    bx lr
@L20e77fc:
    bne @L20e77ac
    cmp r0, #0
    bhi @L20e77ac
    cmn r12, r3, lsl #1
    blo @L20e7790
@L20e7810:
    bne @L20e77ac
    cmp r2, #0
    bhi @L20e77ac
    b @L20e7790
}
