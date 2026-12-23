// asm: backward LZ decompress (crt0) with mcr p15 cache flush
#include <nitro/types.h>

asm void MIi_UncompressBackward(void) {
    cmp r0, #0
    beq @ret
    stmdb sp!, {r4, r5, r6, r7}
    ldmdb r0, {r1, r2}
    add r2, r0, r2
    sub r3, r0, r1, lsr #24
    bic r1, r1, #0xff000000
    sub r1, r0, r1
    mov r4, r2
@loop:
    cmp r3, r1
    ble @flush
    ldrb r5, [r3, #-1]!
    mov r6, #8
@bit:
    subs r6, r6, #1
    blt @loop
    tst r5, #0x80
    bne @ref
    ldrb r0, [r3, #-1]!
    strb r0, [r2, #-1]!
    b @next
@ref:
    ldrb ip, [r3, #-1]!
    ldrb r7, [r3, #-1]!
    orr r7, r7, ip, lsl #8
    bic r7, r7, #0xf000
    add r7, r7, #2
    add ip, ip, #0x20
@copy:
    ldrb r0, [r2, r7]
    strb r0, [r2, #-1]!
    subs ip, ip, #0x10
    bge @copy
@next:
    cmp r3, r1
    mov r5, r5, lsl #1
    bgt @bit
@flush:
    mov r0, #0
    bic r3, r1, #0x1f
@fl:
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r3, c7, c5, 1
    mcr p15, 0, r3, c7, c14, 1
    add r3, r3, #0x20
    cmp r3, r4
    blt @fl
    ldmia sp!, {r4, r5, r6, r7}
@ret:
    bx lr
}
