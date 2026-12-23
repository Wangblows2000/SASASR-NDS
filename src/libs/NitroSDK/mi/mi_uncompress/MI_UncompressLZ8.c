// asm: SDK LZ77 uncompress to VRAM: swpb byte writes, hand-scheduled conditional ARM
#include <nitro/types.h>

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
