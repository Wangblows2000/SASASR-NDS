// asm: byte compare loop; plain C shape, not yet matched
#include <nitro/types.h>

asm s32 MI_CpuCompare(const void *a, const void *b, u32 size) {
    add r12, r0, r2
    cmp r0, r12
    bcs @2
@1:
    ldrb r3, [r0], #1
    ldrb r2, [r1], #1
    subs r2, r3, r2
    movne r0, r2
    bxne lr
    cmp r0, r12
    bcc @1
@2:
    mov r0, #0
    bx lr
}
