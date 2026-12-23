#include <nitro/types.h>
#include "libs/Runtime/fp/d_itod.h"

// asm: MSL soft-float int->double (_dflt): clz normalisation, flag-setting lsls/movs

asm void _dflt(void) {
    ands r2, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r0, #0
    mov r1, #0
    bxeq lr
    mov r3, #0x400
    add r3, r3, #0x1e
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    movs r1, r0
    mov r0, r1, lsl #0x15
    add r1, r1, r1
    orr r1, r2, r1, lsr #12
    orr r1, r1, r3, lsl #20
    bx lr
}

// asm: MSL soft-float unsigned->double (_dfltu): clz normalisation, branch on N flag of caller cmp

asm void _dfltu(void) {
    cmp r0, #0
    mov r1, #0
    bxeq lr
    mov r3, #0x400
    add r3, r3, #0x1e
    bmi @L20e76cc
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
@L20e76cc:
    mov r1, r0
    mov r0, r1, lsl #0x15
    add r1, r1, r1
    mov r1, r1, lsr #0xc
    orr r1, r1, r3, lsl #20
    bx lr
}

