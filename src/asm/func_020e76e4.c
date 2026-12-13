// asm: MSL soft-float double compare: mrs/msr carry-flag clear
#include <nitro/types.h>

asm void func_020e76e4(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @L20e7758
    cmn r12, r3, lsl #1
    bhs @L20e776c
@L20e76f8:
    orrs r12, r3, r1
    bmi @L20e7728
    cmp r1, r3
    cmpeq r0, r2
    movhi r0, #1
    movls r0, #0
    bx lr
@L20e7714:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@L20e7728:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movhi r0, #1
    movls r0, #0
    bx lr
@L20e7758:
    bne @L20e7714
    cmp r0, #0
    bhi @L20e7714
    cmn r12, r3, lsl #1
    blo @L20e76f8
@L20e776c:
    bne @L20e7714
    cmp r2, #0
    bhi @L20e7714
    b @L20e76f8
}
