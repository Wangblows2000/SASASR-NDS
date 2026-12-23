#include <nitro/types.h>
#include "libs/Runtime/fp/f_cmp.h"

// asm: MSL soft-float double compare: mrs/msr carry-flag clear

asm void _dgr(void) {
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

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

asm void _dleq(void) {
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

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

asm void _dls(void) {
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

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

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

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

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

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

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

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

asm void _fgr(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    cmphs r3, r1, lsl #1
    blo @L20e7a78
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movgt r0, #1
    movle r0, #0
    mrs r12, cpsr
    bicle r12, r12, #0x20000000
    orrgt r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@L20e7a78:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
}

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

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

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

asm void _fls(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    cmphs r3, r1, lsl #1
    blo @L20e7b3c
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movlt r0, #1
    movge r0, #0
    mrs r12, cpsr
    orrge r12, r12, #0x20000000
    biclt r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@L20e7b3c:
    mov r0, #0
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
}

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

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

// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)

asm void _fneq(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    blo @L20e7c0c
    cmp r3, r1, lsl #1
    blo @L20e7c0c
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #0
    bne @L20e7bec
    mrs r12, cpsr
    orr r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@L20e7bec:
    cmp r0, r1
    movne r0, #1
    moveq r0, #0
    mrs r12, cpsr
    bicne r12, r12, #0x40000000
    orreq r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@L20e7c0c:
    mov r0, #1
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
}

