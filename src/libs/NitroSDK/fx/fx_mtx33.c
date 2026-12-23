#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_cp.h"

// asm: MTX-style matrix init: stmia block stores C never emits

asm void MTX_Identity33_(void *m) {
    mov r2, #0x1000
    str r2, [r0, #0x20]
    mov r3, #0
    stmia r0!, {r2, r3}
    mov r1, #0
    stmia r0!, {r1, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r3}
    bx lr
}

// asm: 3x3 transpose via ldm/stm register block, C never emits this

asm void MTX_Transpose33_(const fx32 *src, fx32 *dst) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9}
    ldmia r0, {r2, r3, r4, r5, r6, r7, r8, r9, r12}
    stmia r1!, {r2, r5, r8}
    stmia r1!, {r3, r6, r9}
    stmia r1!, {r4, r7, r12}
    ldmfd sp!, {r4, r5, r6, r7, r8, r9}
    bx lr
}

