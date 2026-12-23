#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_uncompress.h"

// asm: SDK LZ77 uncompress to VRAM: swpb byte writes, hand-scheduled conditional ARM

asm void MI_UncompressLZ8(const void *src, void *dest) {
    stmfd sp!, {r4-r7, lr}
    ldr r5, [r0], #4
    mov r2, r5, lsr #8
    mov r7, #0
    tst r5, #0xf
    movne r7, #1
@loop:
    cmp r2, #0
    ble @end
    ldrb lr, [r0], #1
    mov r4, #8
@bits:
    subs r4, r4, #1
    blt @loop
    tst lr, #0x80
    bne @ref
    ldrb r6, [r0], #1
    swpb r6, r6, [r1]
    add r1, r1, #1
    sub r2, r2, #1
    b @next
@ref:
    ldrb r5, [r0]
    cmp r7, #0
    moveq r6, #3
    beq @len
    tst r5, #0xe0
    movne r6, #1
    bne @len
    add r0, r0, #1
    and r6, r5, #0xf
    mov r6, r6, lsl #4
    tst r5, #0x10
    beq @short
    mov r6, r6, lsl #8
    ldrb r5, [r0], #1
    add r6, r6, r5, lsl #4
    add r6, r6, #0x100
@short:
    add r6, r6, #0x11
    ldrb r5, [r0]
@len:
    add r3, r6, r5, asr #4
    add r0, r0, #1
    and r5, r5, #0xf
    mov r12, r5, lsl #8
    ldrb r6, [r0], #1
    orr r5, r6, r12
    add r12, r5, #1
    sub r2, r2, r3
@copy:
    ldrb r5, [r1, -r12]
    swpb r5, r5, [r1]
    add r1, r1, #1
    subs r3, r3, #1
    bgt @copy
@next:
    cmp r2, #0
    movgt lr, lr, lsl #1
    bgt @bits
    b @loop
@end:
    ldmfd sp!, {r4-r7, lr}
    bx lr
}

// asm: SDK LZ77 uncompress, 16-bit writes: hand-scheduled conditional ARM (eors/streqh/moveq)

asm void MI_UncompressLZ16(const void *src, void *dest) {
    stmfd sp!, {r4-r11, lr}
    mov r3, #0
    ldr r8, [r0], #4
    mov r10, r8, lsr #8
    mov r2, #0
    mov r11, #0
    tst r8, #0xf
    movne r11, #1
@loop:
    cmp r10, #0
    ble @end
    ldrb r6, [r0], #1
    mov r7, #8
@bits:
    subs r7, r7, #1
    blt @loop
    tst r6, #0x80
    bne @ref
    ldrb r9, [r0], #1
    orr r3, r3, r9, lsl r2
    sub r10, r10, #1
    eors r2, r2, #8
    streqh r3, [r1], #2
    moveq r3, #0
    b @next
@ref:
    ldrb r9, [r0]
    cmp r11, #0
    moveq r8, #3
    beq @len
    tst r9, #0xe0
    movne r8, #1
    bne @len
    add r0, r0, #1
    and r8, r9, #0xf
    mov r8, r8, lsl #4
    tst r9, #0x10
    beq @short
    mov r8, r8, lsl #8
    ldrb r9, [r0], #1
    add r8, r8, r9, lsl #4
    add r8, r8, #0x100
@short:
    add r8, r8, #0x11
    ldrb r9, [r0]
@len:
    add r5, r8, r9, asr #4
    ldrb r9, [r0], #1
    and r8, r9, #0xf
    mov r4, r8, lsl #8
    ldrb r9, [r0], #1
    orr r8, r9, r4
    add r4, r8, #1
    rsb r8, r2, #8
    and r9, r4, #1
    eor lr, r8, r9, lsl #3
    sub r10, r10, r5
@copy:
    eor lr, lr, #8
    rsb r8, r2, #8
    add r8, r4, r8, lsr #3
    mov r8, r8, lsr #1
    mov r8, r8, lsl #1
    ldrh r9, [r1, -r8]
    mov r8, #0xff
    and r8, r9, r8, lsl lr
    mov r8, r8, asr lr
    orr r3, r3, r8, lsl r2
    eors r2, r2, #8
    streqh r3, [r1], #2
    moveq r3, #0
    subs r5, r5, #1
    bgt @copy
@next:
    cmp r10, #0
    movgt r6, r6, lsl #1
    bgt @bits
    b @loop
@end:
    ldmfd sp!, {r4-r11, lr}
    bx lr
}

