#include <nitro/types.h>
#include "libs/NitroSDK/os/os_reset.h"
#include "engine/Graphics/Display.h"
#include "libs/NitroSDK/os/os_pxi.h"

void OSi_DoResetSystem(void) {
    while (!OSi_IsResetOccurred()) {
    }
    *(vu16 *)0x04000208 = 0;
    ((void (*)(u32))OSi_ReloadRomData)(0);
    OSi_DoBoot();
}

// asm: reset jump: ldmia {r0-r10} register clear, bx to new entry

asm void OSi_DoBoot(void) {
    mov ip, #0x4000000
    str ip, [ip, #0x208]
    ldr r1, =OS_IRQTable
    add r1, r1, #0x3fc0
    add r1, r1, #0x3c
    mov r0, #0
    str r0, [r1]
    ldr r1, =0x04000180
@wait1:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #1
    bne @wait1
    mov r0, #0x100
    strh r0, [r1]
    mov r0, #0
    ldr r3, =0x02fffd9c
    ldr r4, [r3]
    ldr r1, =0x02fffd80
    mov r2, #0x80
    bl OSi_CpuClear32
    str r4, [r3]
    ldr r1, =0x02ffff80
    mov r2, #0x18
    bl OSi_CpuClear32
    ldr r1, =0x02ffff98
    strh r0, [r1]
    ldr r1, =0x02ffff9c
    mov r2, #0x64
    bl OSi_CpuClear32
    ldr r1, =0x04000180
@wait2:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #1
    beq @wait2
    mov r0, #0
    strh r0, [r1]
    ldr r3, =0x02fffe00
    ldr ip, [r3, #0x24]
    mov lr, ip
    ldr r11, =0x02ffff80
    ldmia r11, {r0-r10}
    mov r11, #0
    bx ip
}

// asm: hand-written word fill: stmlt r1!, {r0} store-multiple with writeback, conditional loop without a guard branch

// r0 = fill value, r1 = destination, r2 = size in bytes
asm void OSi_CpuClear32(void) {
    add ip, r1, r2
@loop:
    cmp r1, ip
    stmltia r1!, {r0}
    blt @loop
    bx lr
}

// asm: reset path: mcr p15 cache clean/invalidate, conditional bl chain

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

// asm: card ROM read loop; plain MMIO loads/stores, not yet matched in C

asm void OSi_ReadCardRom32(void) {
    stmdb sp!, {r4-r8, lr}
    ldr r4, =0x02fffe60
    ldr r3, =0x000001ff
    ldr r5, [r4]
    and r4, r0, r3
    bic r3, r5, #0x7000000
    ldr r5, =0x040001a4
    orr r3, r3, #0xa1000000
    rsb ip, r4, #0
@busy:
    ldr r4, [r5]
    tst r4, #0x80000000
    bne @busy
    ldr r7, =0x040001a1
    mov r4, #0x80
    strb r4, [r7]
    cmp ip, r2
    add r0, r0, ip
    ldmgeia sp!, {r4-r8, pc}
    ldr r4, =0x04100010
    mov r6, #0xb7
    mov r5, #0
@block:
    strb r6, [r7, #7]
    mov lr, r0, lsr #24
    strb lr, [r7, #8]
    mov lr, r0, lsr #16
    strb lr, [r7, #9]
    mov lr, r0, lsr #8
    strb lr, [r7, #0xa]
    strb r0, [r7, #0xb]
    strb r5, [r7, #0xc]
    strb r5, [r7, #0xd]
    strb r5, [r7, #0xe]
    str r3, [r7, #3]
@poll:
    ldr r8, [r7, #3]
    tst r8, #0x800000
    beq @next
    cmp ip, #0
    ldr lr, [r4]
    blt @skip
    cmp ip, r2
    strlt lr, [r1, ip]
@skip:
    add ip, ip, #4
@next:
    tst r8, #0x80000000
    bne @poll
    cmp ip, r2
    add r0, r0, #0x200
    blt @block
    ldmia sp!, {r4-r8, pc}
}

