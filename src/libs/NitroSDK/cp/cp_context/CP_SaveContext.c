// asm: CP context save: hand-scheduled ldm/stm of divider/sqrt regs
#include <nitro/types.h>

asm void CP_SaveContext(void) {
    ldr r1, =0x04000290
    stmdb sp!, {r4}
    ldmia r1, {r2, r3, r4, ip}
    stmia r0!, {r2, r3, r4, ip}
    ldrh ip, [r1, #-0x10]
    add r1, r1, #0x28
    ldmia r1, {r2, r3}
    stmia r0!, {r2, r3}
    and ip, ip, #3
    ldrh r2, [r1, #-8]
    strh ip, [r0]
    and r2, r2, #1
    strh r2, [r0, #2]
    ldmia sp!, {r4}
    bx lr
}
