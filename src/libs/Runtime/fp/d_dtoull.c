// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>
#include "libs/Runtime/fp/d_dtoull.h"

asm void _ll_ufrom_d(void) {
    tst r1, #0x80000000
    bne @L20e8424
    ldr r2, =0x0000043e
    subs r2, r2, r1, lsr #20
    blt @L20e843c
    cmp r2, #0x40
    bge @L20e8418
    mov r12, r1, lsl #0xb
    orr r12, r12, #0x80000000
    orr r12, r12, r0, lsr #21
    cmp r2, #0x20
    ble @L20e8400
    sub r2, r2, #0x20
    mov r1, #0
    mov r0, r12, lsr r2
    bx lr
@L20e8400:
    mov r3, r0, lsl #0xb
    mov r1, r12, lsr r2
    mov r0, r3, lsr r2
    rsb r2, r2, #0x20
    orr r0, r0, r12, lsl r2
    bx lr
@L20e8418:
    mov r1, #0
    mov r0, #0
    bx lr
@L20e8424:
    cmn r1, #0x100000
    cmpeq r0, #0
    bhi @L20e843c
    mov r1, #0
    mov r0, #0
    bx lr
@L20e843c:
    mvn r1, #0
    mvn r0, #0
    bx lr
}
