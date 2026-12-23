// asm: MSL soft-float/64-bit runtime helper (hand-written ARM)
#include <nitro/types.h>
#include "libs/Runtime/fp/f_ftoi.h"

asm void _ffix(void) {
    bic r1, r0, #0x80000000
    mov r2, #0x9e
    subs r2, r2, r1, lsr #23
    ble @L20e8374
    mov r1, r1, lsl #8
    orr r1, r1, #0x80000000
    cmp r0, #0
    mov r0, r1, lsr r2
    rsbmi r0, r0, #0
    bx lr
@L20e8374:
    mvn r0, r0, asr #31
    add r0, r0, #0x80000000
    bx lr
}
