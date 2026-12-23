// asm: MSL soft-float single multiply (hand-written ARM; clz, flag-chained conditional code)
#include <nitro/types.h>
#include "libs/Runtime/fp/f_mul.h"

asm void _fmul(void) {
    eor r2, r0, r1
    and r2, r2, #0x80000000
    mov r12, #0xff
    ands r3, r12, r0, lsr #23
    mov r0, r0, lsl #8
    cmpne r3, #0xff
    beq @L20e8664
    orr r0, r0, #0x80000000
    ands r12, r12, r1, lsr #23
    mov r1, r1, lsl #8
    cmpne r12, #0xff
    beq @L20e86a4
    orr r1, r1, #0x80000000
@L20e861c:
    add r12, r3, r12
    umull r1, r3, r0, r1
    movs r0, r3
    addpl r0, r0, r0
    subpl r12, r12, #1
    subs r12, r12, #0x7f
    bmi @L20e8730
    cmp r12, #0xfe
    bge @L20e879c
    ands r3, r0, #0xff
    orr r0, r2, r0, lsr #8
    add r0, r0, r12, lsl #23
    tst r3, #0x80
    bxeq lr
    orrs r1, r1, r3, lsl #25
    andeqs r3, r0, #1
    addne r0, r0, #1
    bx lr
@L20e8664:
    cmp r3, #0
    beq @L20e86b8
    movs r0, r0, lsl #1
    bne @L20e878c
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq @L20e8698
    cmp r12, #0xff
    blt @L20e8780
    cmp r1, #0
    beq @L20e8780
    b @L20e878c
@L20e8698:
    cmp r1, #0
    beq @L20e8794
    b @L20e8780
@L20e86a4:
    cmp r12, #0
    beq @L20e8714
@L20e86ac:
    movs r1, r1, lsl #1
    bne @L20e878c
    b @L20e8780
@L20e86b8:
    movs r0, r0, lsl #1
    beq @L20e86f0
    mov r0, r0, lsr #1
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #1
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq @L20e8714
    cmp r12, #0xff
    beq @L20e86ac
    orr r1, r1, #0x80000000
    b @L20e861c
@L20e86f0:
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq @L20e87c0
    cmp r12, #0xff
    blt @L20e87c0
    cmp r1, #0
    beq @L20e8794
    b @L20e878c
@L20e8714:
    movs r1, r1, lsl #1
    beq @L20e87c0
    mov r1, r1, lsr #1
    clz r12, r1
    movs r1, r1, lsl r12
    rsb r12, r12, #1
    b @L20e861c
@L20e8730:
    cmn r12, #0x18
    beq @L20e8778
    bmi @L20e87b8
    cmp r1, #0
    orrne r0, r0, #1
    mov r3, r0
    mov r0, r0, lsr #8
    rsb r12, r12, #0
    orr r0, r2, r0, lsr r12
    rsb r12, r12, #0x18
    movs r1, r3, lsl r12
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@L20e8778:
    mov r0, r0, lsl #1
    b @L20e87a8
@L20e8780:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@L20e878c:
    mvn r0, #0x80000000
    bx lr
@L20e8794:
    mvn r0, #0x80000000
    bx lr
@L20e879c:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@L20e87a8:
    movs r1, r0
    mov r0, r2
    addne r0, r0, #1
    bx lr
@L20e87b8:
    mov r0, r2
    bx lr
@L20e87c0:
    mov r0, r2
    bx lr
}
