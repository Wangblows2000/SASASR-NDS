// asm: IME save + VCOUNT wait; plain loads/stores, not yet matched in C
#include <nitro/types.h>

asm void OSi_WaitVCount0(void) {
    mov r12, #0x4000000
    ldr r1, [r12, #0x208]
    str r12, [r12, #0x208]
@1:
    ldrh r0, [r12, #6]
    cmp r0, #0
    bne @1
    str r1, [r12, #0x208]
    bx lr
}
