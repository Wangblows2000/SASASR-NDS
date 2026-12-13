// asm: hand-written ARM halfword-safe byte copy (VRAM-safe 8-bit copy); not compiler output
#include <nitro/types.h>

asm void func_020d5208(const void *src, void *dst, u32 size) {
    cmp r2, #0
    bxeq lr
    tst r1, #1
    beq @L20d5248
    ldrh r12, [r1, #-1]
    and r12, r12, #0xff
    tst r0, #1
    ldrneh r3, [r0, #-1]
    movne r3, r3, lsr #8
    ldreqh r3, [r0]
    orr r3, r12, r3, lsl #8
    strh r3, [r1, #-1]
    add r0, r0, #1
    add r1, r1, #1
    subs r2, r2, #1
    bxeq lr
@L20d5248:
    eor r12, r1, r0
    tst r12, #1
    beq @L20d529c
    bic r0, r0, #1
    ldrh r12, [r0], #2
    mov r3, r12, lsr #8
    subs r2, r2, #2
    blo @L20d5280
@L20d5268:
    ldrh r12, [r0], #2
    orr r12, r3, r12, lsl #8
    strh r12, [r1], #2
    mov r3, r12, lsr #0x10
    subs r2, r2, #2
    bhs @L20d5268
@L20d5280:
    tst r2, #1
    bxeq lr
    ldrh r12, [r1]
    and r12, r12, #0xff00
    orr r12, r12, r3
    strh r12, [r1]
    bx lr
@L20d529c:
    tst r12, #2
    beq @L20d52c8
    bics r3, r2, #1
    beq @L20d5314
    sub r2, r2, r3
    add r12, r3, r1
@L20d52b4:
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    cmp r1, r12
    blo @L20d52b4
    b @L20d5314
@L20d52c8:
    cmp r2, #2
    blo @L20d5314
    tst r1, #2
    beq @L20d52e8
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    subs r2, r2, #2
    bxeq lr
@L20d52e8:
    bics r3, r2, #3
    beq @L20d5308
    sub r2, r2, r3
    add r12, r3, r1
@L20d52f8:
    ldr r3, [r0], #4
    str r3, [r1], #4
    cmp r1, r12
    blo @L20d52f8
@L20d5308:
    tst r2, #2
    ldrneh r3, [r0], #2
    strneh r3, [r1], #2
@L20d5314:
    tst r2, #1
    bxeq lr
    ldrh r2, [r1]
    ldrh r0, [r0]
    and r2, r2, #0xff00
    and r0, r0, #0xff
    orr r0, r2, r0
    strh r0, [r1]
    bx lr
}
