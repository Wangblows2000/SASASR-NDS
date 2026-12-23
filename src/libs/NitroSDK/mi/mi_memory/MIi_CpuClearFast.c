// asm: MI_CpuClearFast-style: conditional stmltia 8-reg block fill
#include <nitro/types.h>

asm void MIi_CpuClearFast(u32 data, void *dest, u32 size) {
    stmfd sp!, {r4-r9}
    add r9, r1, r2
    mov r12, r2, lsr #5
    add r12, r1, r12, lsl #5
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
@1:
    cmp r1, r12
    stmltia r1!, {r0, r2-r8}
    blt @1
@2:
    cmp r1, r9
    stmltia r1!, {r0}
    blt @2
    ldmfd sp!, {r4-r9}
    bx lr
}
