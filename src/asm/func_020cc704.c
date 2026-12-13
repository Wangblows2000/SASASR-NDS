// asm: thumb rotation-matrix fill with hand-picked registers (zero in r3), C reorders stores
#include <nitro/types.h>

#pragma thumb on

asm void func_020cc704(fx32 *m, fx32 s, fx32 c) {
    str r2, [r0]
    str r2, [r0, #0x20]
    mov r3, #0
    str r3, [r0, #4]
    str r3, [r0, #0xc]
    str r3, [r0, #0x14]
    str r3, [r0, #0x1c]
    neg r2, r1
    mov r3, #1
    lsl r3, r3, #0xc
    str r1, [r0, #0x18]
    str r2, [r0, #8]
    str r3, [r0, #0x10]
    bx lr
}

#pragma thumb reset
