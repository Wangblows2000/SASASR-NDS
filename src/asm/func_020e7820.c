// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>

asm void func_020e7820(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @L20e7898
    cmn r12, r3, lsl #1
    bhs @L20e78ac
@L20e7834:
    orrs r12, r3, r1
    bmi @L20e7864
    cmp r1, r3
    cmpeq r0, r2
    movlo r0, #1
    movhs r0, #0
    bx lr
@L20e7850:
    mov r0, #0
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@L20e7864:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0
    bne @L20e7884
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bxeq lr
@L20e7884:
    cmp r3, r1
    cmpeq r2, r0
    movlo r0, #1
    movhs r0, #0
    bx lr
@L20e7898:
    bne @L20e7850
    cmp r0, #0
    bhi @L20e7850
    cmn r12, r3, lsl #1
    blo @L20e7834
@L20e78ac:
    bne @L20e7850
    cmp r2, #0
    bhi @L20e7850
    b @L20e7834
}
