// asm: SDK qsort: swp/swpb swaps, clz-sized dynamic stack frame
#include <nitro/types.h>
#include "libs/NitroSDK/math/qsort.h"

asm void MATH_QSort(void *base, u32 n, u32 size, int (*cmp)(const void *, const void *), void *stack) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    cmp r1, #1
    ble @L20d0f58
    ldr r4, [sp, #0x24]
    mov r11, r3
    mov r8, r2
    cmp r4, #0
    bne @L20d0d10
    clz r2, r1
    rsb r2, r2, #0x20
    mov r2, r2, lsl #3
    sub sp, sp, r2
    mov r4, sp
    str r2, [sp, #-4]!
@L20d0d10:
    sub r1, r1, #1
    mla r1, r1, r8, r0
    mov r5, r4
    str r0, [r4], #4
    str r1, [r4], #4
    clz r2, r8
    rsb r2, r2, #0x20
    str r2, [sp, #-4]!
@L20d0d30:
    cmp r4, r5
    beq @L20d0f40
    ldr r7, [r4, #-4]
    ldr r6, [r4, #-8]!
    sub r2, r7, r6
    cmp r2, r8
    bne @L20d0da4
    mov r0, r6
    mov r1, r7
    blx r11
    cmp r0, #0
    ble @L20d0d30
    mov r0, r8
    tst r0, #3
    beq @L20d0d88
@L20d0d6c:
    ldrb r1, [r6]
    subs r0, r0, #1
    swpb r1, r1, [r7]
    add r7, r7, #1
    strb r1, [r6], #1
    bne @L20d0d6c
    b @L20d0d30
@L20d0d88:
    ldr r1, [r6]
    subs r0, r0, #4
    swp r1, r1, [r7]
    add r7, r7, #4
    str r1, [r6], #4
    bne @L20d0d88
    b @L20d0d30
@L20d0da4:
    ldr r3, [sp]
    sub r2, r7, r6
    mov r2, r2, lsr r3
    mla r2, r2, r8, r6
    mov r3, r6
    mov r0, r8
    mov r2, r2
    tst r0, #3
    beq @L20d0de4
@L20d0dc8:
    ldrb r1, [r2]
    subs r0, r0, #1
    swpb r1, r1, [r3]
    add r3, r3, #1
    strb r1, [r2], #1
    bne @L20d0dc8
    b @L20d0dfc
@L20d0de4:
    ldr r1, [r2]
    subs r0, r0, #4
    swp r1, r1, [r3]
    add r3, r3, #4
    str r1, [r2], #4
    bne @L20d0de4
@L20d0dfc:
    mov r9, r6
    mov r10, r7
    add r9, r9, r8
@L20d0e08:
    cmp r9, r7
    bge @L20d0e28
    mov r1, r6
    mov r0, r9
    blx r11
    cmp r0, #0
    addlt r9, r9, r8
    blt @L20d0e08
@L20d0e28:
    mov r1, r6
    mov r0, r10
    blx r11
    cmp r0, #0
    subgt r10, r10, r8
    bgt @L20d0e28
    cmp r9, r10
    bge @L20d0ea0
    mov r2, r9
    mov r3, r10
    mov r0, r8
    tst r0, #3
    beq @L20d0e78
@L20d0e5c:
    ldrb r1, [r2]
    subs r0, r0, #1
    swpb r1, r1, [r3]
    add r3, r3, #1
    strb r1, [r2], #1
    bne @L20d0e5c
    b @L20d0e90
@L20d0e78:
    ldr r1, [r2]
    subs r0, r0, #4
    swp r1, r1, [r3]
    add r3, r3, #4
    str r1, [r2], #4
    bne @L20d0e78
@L20d0e90:
    add r9, r9, r8
    sub r10, r10, r8
    cmp r9, r10
    ble @L20d0e08
@L20d0ea0:
    mov r2, r6
    mov r3, r10
    mov r0, r8
    tst r0, #3
    beq @L20d0ed0
@L20d0eb4:
    ldrb r1, [r2]
    subs r0, r0, #1
    swpb r1, r1, [r3]
    add r3, r3, #1
    strb r1, [r2], #1
    bne @L20d0eb4
    b @L20d0ee8
@L20d0ed0:
    ldr r1, [r2]
    subs r0, r0, #4
    swp r1, r1, [r3]
    add r3, r3, #4
    str r1, [r2], #4
    bne @L20d0ed0
@L20d0ee8:
    sub r2, r10, r6
    sub r3, r7, r10
    cmp r2, r3
    ble @L20d0f1c
    sub r2, r10, r8
    cmp r6, r2
    strlt r6, [r4], #4
    strlt r2, [r4], #4
    add r2, r10, r8
    cmp r2, r7
    strlt r2, [r4], #4
    strlt r7, [r4], #4
    b @L20d0d30
@L20d0f1c:
    add r2, r10, r8
    cmp r2, r7
    strlt r2, [r4], #4
    strlt r7, [r4], #4
    sub r2, r10, r8
    cmp r6, r2
    strlt r6, [r4], #4
    strlt r2, [r4], #4
    b @L20d0d30
@L20d0f40:
    add sp, sp, #4
    sub r4, r4, #4
    cmp r4, sp
    ldreq r0, [sp]
    addeq r0, r0, #4
    addeq sp, sp, r0
@L20d0f58:
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    bx lr
}
