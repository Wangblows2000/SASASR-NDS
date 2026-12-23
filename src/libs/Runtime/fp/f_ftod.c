// asm: MSL soft-float float->double (_f2d): clz denormal normalisation, flag tricks
#include <nitro/types.h>
#include "libs/Runtime/fp/f_ftod.h"

asm void _f2d(void) {
    and r2, r0, #0x80000000
    mov r12, r0, lsr #0x17
    mov r3, r0, lsl #9
    ands r12, r12, #0xff
    beq @L20e7c50
    cmp r12, #0xff
    beq @L20e7c7c
@L20e7c3c:
    add r12, r12, #0x380
    mov r0, r3, lsl #0x14
    orr r1, r2, r3, lsr #12
    orr r1, r1, r12, lsl #20
    bx lr
@L20e7c50:
    cmp r3, #0
    bne @L20e7c64
    mov r1, r2
    mov r0, #0
    bx lr
@L20e7c64:
    mov r3, r3, lsr #1
    clz r12, r3
    movs r3, r3, lsl r12
    rsb r12, r12, #1
    add r3, r3, r3
    b @L20e7c3c
@L20e7c7c:
    cmp r3, #0
    bhi @L20e7c94
    ldr r1, =0x7ff00000
    orr r1, r1, r2
    mov r0, #0
    bx lr
@L20e7c94:
    mvn r0, #0
    bic r1, r0, #0x80000000
    bx lr
}
