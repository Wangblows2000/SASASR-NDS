// asm: thumb stack canary init; link-time stack-size constants in pool
#include <nitro/types.h>

extern u8 OS_IRQTable[];

#pragma thumb on

asm void OS_SetIrqStackChecker(void) {
    ldr r3, =OS_IRQTable
    ldr r1, =0xfddb597d
    ldr r0, =0x3f7c
    ldr r2, =0x7bf9dd5b
    str r1, [r3, r0]
    add r0, r0, #4
    add r1, r3, r0
    ldr r0, =0x800
    sub r0, r1, r0
    str r2, [r0]
    bx lr
}

#pragma thumb reset
