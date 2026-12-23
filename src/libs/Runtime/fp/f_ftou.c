// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>
#include "libs/Runtime/fp/f_ftou.h"

asm void _ffixu(void) {
    tst r0, #0x80000000
    bne @L20e83a4
    mov r1, #0x9e
    subs r1, r1, r0, lsr #23
    blt @L20e83b8
    mov r2, r0, lsl #8
    orr r0, r2, #0x80000000
    mov r0, r0, lsr r1
    bx lr
@L20e83a4:
    mov r2, #0xff000000
    cmp r2, r0, lsl #1
    movhs r0, #0
    mvnlo r0, #0
    bx lr
@L20e83b8:
    mvn r0, #0
    bx lr
}
