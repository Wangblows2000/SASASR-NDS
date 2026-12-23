#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_uncomp_stream.h"

#pragma thumb on

void MI_InitUncompContextLZ(u8 *p0, s32 p1, u8 *p2) {
    s32 t0 = *(u32 *)p2;
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = ((u32)t0 >> 8);
    *(u8 *)((u8 *)p0 + 0x11) = 3;
    *(u8 *)((u8 *)p0 + 0xf) = 0;
    *(u8 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u16 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0xe) = 0;
    s32 v1 = 0;
    if (((u32)(t0 << 0x1c) >> 0x1c) != 0) {
        v1 = 1;
    }
    *(u8 *)((u8 *)p0 + 0x12) = v1;
}

#pragma thumb reset

// asm: SDK streaming LZ77 uncompress (8-bit): swpb byte stores, hand-scheduled register state machine

asm s32 MI_ReadUncompLZ8(void *ctx, const u8 *src, u32 len) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11}
    ldr r3, [r0]
    ldr r4, [r0, #4]
    ldrb r5, [r0, #0xf]
    ldrb r6, [r0, #0x10]
    ldr r7, [r0, #8]
    ldrb r8, [r0, #0x11]
    ldrb r11, [r0, #0x12]
@L20d5c10:
    cmp r4, #0
    ble @L20d5d4c
    cmp r6, #0
    beq @L20d5d34
@L20d5c20:
    cmp r2, #0
    beq @L20d5d4c
    tst r5, #0x80
    bne @L20d5c48
    ldrb r9, [r1], #1
    sub r4, r4, #1
    sub r2, r2, #1
    swpb r9, r9, [r3]
    add r3, r3, #1
    b @L20d5d20
@L20d5c48:
    cmp r8, #0
    beq @L20d5ce4
    cmp r11, #1
    bne @L20d5cd0
    subs r8, r8, #1
    beq @L20d5cb8
    cmp r8, #1
    beq @L20d5cac
    ldrb r7, [r1], #1
    tst r7, #0xe0
    beq @L20d5c80
    add r7, r7, #0x10
    mov r8, #0
    b @L20d5cdc
@L20d5c80:
    mov r10, #0x110
    tst r7, #0x10
    beq @L20d5c9c
    and r7, r7, #0xf
    add r10, r10, #0x1000
    add r7, r10, r7, lsl #16
    b @L20d5cc4
@L20d5c9c:
    and r7, r7, #0xf
    add r7, r10, r7, lsl #8
    mov r8, #1
    b @L20d5cc4
@L20d5cac:
    ldrb r10, [r1], #1
    add r7, r7, r10, lsl #8
    b @L20d5cc4
@L20d5cb8:
    ldrb r10, [r1], #1
    add r7, r7, r10
    b @L20d5cdc
@L20d5cc4:
    subs r2, r2, #1
    beq @L20d5d4c
    b @L20d5c48
@L20d5cd0:
    ldrb r7, [r1], #1
    add r7, r7, #0x30
    mov r8, #0
@L20d5cdc:
    subs r2, r2, #1
    beq @L20d5d4c
@L20d5ce4:
    and r9, r7, #0xf
    mov r10, r9, lsl #8
    ldrb r9, [r1], #1
    mov r8, #3
    sub r2, r2, #1
    orr r9, r9, r10
    add r9, r9, #1
    movs r7, r7, asr #4
    beq @L20d5d20
@L20d5d08:
    ldrb r10, [r3, -r9]
    sub r4, r4, #1
    swpb r10, r10, [r3]
    add r3, r3, #1
    subs r7, r7, #1
    bgt @L20d5d08
@L20d5d20:
    cmp r4, #0
    beq @L20d5d4c
    mov r5, r5, lsl #1
    subs r6, r6, #1
    bne @L20d5c20
@L20d5d34:
    cmp r2, #0
    beq @L20d5d4c
    ldrb r5, [r1], #1
    mov r6, #8
    sub r2, r2, #1
    b @L20d5c10
@L20d5d4c:
    str r3, [r0]
    str r4, [r0, #4]
    strb r5, [r0, #0xf]
    strb r6, [r0, #0x10]
    str r7, [r0, #8]
    strb r8, [r0, #0x11]
    strb r11, [r0, #0x12]
    mov r0, r4
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11}
    bx lr
}

// asm: SDK streaming LZ77 uncompress (16-bit): conditional halfword stores, hand-scheduled register state machine

asm s32 MI_ReadUncompLZ16(void *ctx, const u8 *src, u32 len) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}
    ldr r3, [r0]
    ldr r4, [r0, #4]
    ldrb r5, [r0, #0xf]
    ldrb r6, [r0, #0x10]
    ldr r7, [r0, #8]
    ldrb r8, [r0, #0x11]
    ldrh r9, [r0, #0xc]
    ldrb r10, [r0, #0xe]
    ldrb lr, [r0, #0x12]
    stmdb sp!, {r0}
@L20d5da0:
    cmp r4, #0
    ble @L20d5f30
    cmp r6, #0
    beq @L20d5f18
@L20d5db0:
    cmp r2, #0
    beq @L20d5f30
    tst r5, #0x80
    bne @L20d5dec
    ldrb r11, [r1], #1
    sub r2, r2, #1
    orr r9, r9, r11, lsl r10
    add r10, r10, #8
    cmp r10, #0x10
    bne @L20d5f04
    strh r9, [r3], #2
    sub r4, r4, #2
    mov r9, #0
    mov r10, #0
    b @L20d5f04
@L20d5dec:
    cmp r8, #0
    beq @L20d5e88
    cmp lr, #1
    bne @L20d5e74
    subs r8, r8, #1
    beq @L20d5e5c
    cmp r8, #1
    beq @L20d5e50
    ldrb r7, [r1], #1
    tst r7, #0xe0
    beq @L20d5e24
    add r7, r7, #0x10
    mov r8, #0
    b @L20d5e80
@L20d5e24:
    mov r11, #0x110
    tst r7, #0x10
    beq @L20d5e40
    and r7, r7, #0xf
    add r11, r11, #0x1000
    add r7, r11, r7, lsl #16
    b @L20d5e68
@L20d5e40:
    and r7, r7, #0xf
    add r7, r11, r7, lsl #8
    mov r8, #1
    b @L20d5e68
@L20d5e50:
    ldrb r11, [r1], #1
    add r7, r7, r11, lsl #8
    b @L20d5e68
@L20d5e5c:
    ldrb r11, [r1], #1
    add r7, r7, r11
    b @L20d5e80
@L20d5e68:
    subs r2, r2, #1
    beq @L20d5f30
    b @L20d5dec
@L20d5e74:
    ldrb r7, [r1], #1
    add r7, r7, #0x30
    mov r8, #0
@L20d5e80:
    subs r2, r2, #1
    beq @L20d5f30
@L20d5e88:
    and r11, r7, #0xf
    mov r12, r11, lsl #8
    ldrb r11, [r1], #1
    mov r8, #3
    sub r2, r2, #1
    orr r11, r11, r12
    add r11, r11, #1
    movs r7, r7, asr #4
    beq @L20d5f04
@L20d5eac:
    subs r12, r11, r10, lsr #3
    bne @L20d5ec0
    and r0, r9, #0xf
    orr r9, r9, r0, lsl #8
    b @L20d5ee0
@L20d5ec0:
    add r0, r12, #1
    mov r0, r0, lsr #1
    sub r0, r3, r0, lsl #1
    ldrh r0, [r0]
    tst r12, #1
    movne r0, r0, lsr #8
    andeq r0, r0, #0xff
    orr r9, r9, r0, lsl r10
@L20d5ee0:
    add r10, r10, #8
    cmp r10, #0x10
    bne @L20d5efc
    strh r9, [r3], #2
    sub r4, r4, #2
    mov r9, #0
    mov r10, #0
@L20d5efc:
    subs r7, r7, #1
    bgt @L20d5eac
@L20d5f04:
    cmp r4, #0
    beq @L20d5f30
    mov r5, r5, lsl #1
    subs r6, r6, #1
    bne @L20d5db0
@L20d5f18:
    cmp r2, #0
    beq @L20d5f30
    ldrb r5, [r1], #1
    mov r6, #8
    sub r2, r2, #1
    b @L20d5da0
@L20d5f30:
    ldmia sp!, {r0}
    str r3, [r0]
    str r4, [r0, #4]
    strb r5, [r0, #0xf]
    strb r6, [r0, #0x10]
    str r7, [r0, #8]
    strb r8, [r0, #0x11]
    strh r9, [r0, #0xc]
    strb r10, [r0, #0xe]
    strb lr, [r0, #0x12]
    mov r0, r4
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}
    bx lr
}

