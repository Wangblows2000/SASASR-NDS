// asm: reset path: mcr p15 cache clean/invalidate, conditional bl chain
#include <nitro/types.h>

void OSi_ReadCardRom32(void);

asm void OSi_ReloadRomData(void) {
    stmdb sp!, {r4, lr}
    mov r4, r0
    cmp r4, #0
    movne r0, #0
    ldreq r0, =0x02fffc2c
    ldreq r0, [r0]
    stmdb sp!, {r0}
    cmp r0, #0x8000
    ldrhs r1, =0x02fffe00
    movhs r2, #0x160
    blhs OSi_ReadCardRom32
    ldr ip, =0x02fffe00
    ldr r0, [ip, #0x20]
    ldr r1, [ip, #0x28]
    ldr r2, [ip, #0x2c]
    ldr r3, [sp]
    add r0, r0, r3
    subs r3, r0, #0x8000
    movlt r0, #0x8000
    sublt r1, r1, r3
    addlt r2, r2, r3
    cmp r2, #0
    blgt OSi_ReadCardRom32
    ldr ip, =0x02fffe00
    ldr r0, [ip, #0x30]
    ldr r1, [ip, #0x38]
    ldr r2, [ip, #0x3c]
    ldr r3, [sp]
    add r0, r0, r3
    cmp r2, #0
    blgt OSi_ReadCardRom32
    ldmia sp!, {r0}
    mov r1, #0
@outer:
    mov r0, #0
@inner:
    orr r2, r1, r0
    mcr p15, 0, r2, c7, c10, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt @inner
    adds r1, r1, #0x40000000
    bne @outer
    mov r0, #0
    mcr p15, 0, r0, c7, c6, 0
    mcr p15, 0, r0, c7, c5, 0
    mcr p15, 0, r0, c7, c10, 4
    ldmia sp!, {r4, pc}
}
