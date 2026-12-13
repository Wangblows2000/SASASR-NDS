// asm: thumb rotation-matrix fill with stmia r0! block stores C never emits
#include <nitro/types.h>

#pragma thumb on

asm void func_020cc720(fx32 *m, fx32 s, fx32 c) {
    stmia r0!, {r2}
    mov r3, #0
    stmia r0!, {r1, r3}
    neg r1, r1
    stmia r0!, {r1, r2}
    mov r1, #1
    lsl r1, r1, #0xc
    str r3, [r0]
    str r3, [r0, #4]
    str r3, [r0, #8]
    str r1, [r0, #0xc]
    bx lr
}

#pragma thumb reset
