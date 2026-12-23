// asm: MSL soft-float double->float (_d2f): ARM conditional execution, flag tricks
#include <nitro/types.h>
#include "libs/Runtime/fp/d_dtof.h"

asm void _d2f(void) {
    and r2, r1, #0x80000000
    mov r12, r1, lsr #0x14
    bics r12, r12, #0x800
    beq @L20e75dc
    mov r3, r12, lsl #0x15
    cmn r3, #0x200000
    bhs @L20e75c0
    subs r12, r12, #0x380
    bls @L20e75ec
    cmp r12, #0xff
    bge @L20e765c
    mov r1, r1, lsl #0xc
    orr r3, r2, r1, lsr #9
    orr r3, r3, r0, lsr #29
    movs r1, r0, lsl #3
    orr r0, r3, r12, lsl #23
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@L20e75c0:
    orrs r3, r0, r1, lsl #12
    bne @L20e75d4
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@L20e75d4:
    mvn r0, #0x80000000
    bx lr
@L20e75dc:
    orrs r3, r0, r1, lsl #12
    bne @L20e7654
    mov r0, r2
    bx lr
@L20e75ec:
    cmn r12, #0x17
    beq @L20e7640
    bmi @L20e7654
    mov r1, r1, lsl #0xb
    orr r1, r1, #0x80000000
    mov r3, r1, lsr #8
    orr r3, r3, r0, lsr #29
    rsb r12, r12, #1
    movs r1, r0, lsl #3
    orr r0, r2, r3, lsr r12
    rsb r12, r12, #0x20
    mov r3, r3, lsl r12
    orrne r3, r3, #1
    movs r1, r3
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@L20e7640:
    orr r0, r0, r1, lsl #12
    movs r1, r0
    mov r0, r2
    addne r0, r0, #1
    bx lr
@L20e7654:
    mov r0, r2
    bx lr
@L20e765c:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
}
