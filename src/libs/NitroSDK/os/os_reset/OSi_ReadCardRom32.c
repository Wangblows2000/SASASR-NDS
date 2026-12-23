// asm: card ROM read loop; plain MMIO loads/stores, not yet matched in C
#include <nitro/types.h>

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
