#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_memory_cpu.h"

// asm: byte compare loop; plain C shape, not yet matched

asm s32 MI_CpuCompare(const void *a, const void *b, u32 size) {
    add r12, r0, r2
    cmp r0, r12
    bcs @2
@1:
    ldrb r3, [r0], #1
    ldrb r2, [r1], #1
    subs r2, r3, r2
    movne r0, r2
    bxne lr
    cmp r0, r12
    bcc @1
@2:
    mov r0, #0
    bx lr
}

// asm: byte copy (src,dst,n) with jump-table small path and 8-reg ldm/stm shifted-merge loops

asm void MI_CpuCopy(void) {
    cmp r2, #8
    bgt @L20d53c0
    rsb r3, r2, #8
    add pc, pc, r3, lsl #3
    mov r0, r0
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    bx lr
@L20d53c0:
    tst r0, #1
    subne r2, r2, #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    tst r0, #2
    subne r2, r2, #2
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    and r3, r1, #3
    bic r1, r1, #3
    cmp r3, #0
    beq @L20d540c
    cmp r3, #1
    beq @L20d5448
    cmp r3, #2
    beq @L20d54e0
    b @L20d5578
@L20d540c:
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #0x20
@L20d5414:
    ldmgeia r0!, {r4, r5, r6, r7, r8, r9, r10, lr}
    stmgeia r1!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subges r2, r2, #0x20
    bge @L20d5414
    add r2, r2, #0x20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #4
@L20d5430:
    ldrge r3, [r0], #4
    strge r3, [r1], #4
    subges r2, r2, #4
    bge @L20d5430
    add r2, r2, #4
    b @L20d5610
@L20d5448:
    ldr r12, [r1]
    mov r12, r12, lsl #0x18
    mov r12, r12, lsr #0x18
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #0x20
@L20d545c:
    ldmgeia r0!, {r4, r5, r6, r7, r8, r9, r10, lr}
    movge r3, r4, lsr #0x18
    orrge r4, r12, r4, lsl #8
    movge r12, r5, lsr #0x18
    orrge r5, r3, r5, lsl #8
    movge r3, r6, lsr #0x18
    orrge r6, r12, r6, lsl #8
    movge r12, r7, lsr #0x18
    orrge r7, r3, r7, lsl #8
    movge r3, r8, lsr #0x18
    orrge r8, r12, r8, lsl #8
    movge r12, r9, lsr #0x18
    orrge r9, r3, r9, lsl #8
    movge r3, r10, lsr #0x18
    orrge r10, r12, r10, lsl #8
    movge r12, lr, lsr #0x18
    orrge lr, r3, lr, lsl #8
    stmgeia r1!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subges r2, r2, #0x20
    bge @L20d545c
    add r2, r2, #0x20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #4
@L20d54b8:
    ldrge r3, [r0], #4
    orrge r12, r12, r3, lsl #8
    strge r12, [r1], #4
    movge r12, r3, lsr #0x18
    subges r2, r2, #4
    bge @L20d54b8
    add r2, r2, #4
    sub r0, r0, #1
    add r2, r2, #1
    b @L20d5610
@L20d54e0:
    ldr r12, [r1]
    mov r12, r12, lsl #0x10
    mov r12, r12, lsr #0x10
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #0x20
@L20d54f4:
    ldmgeia r0!, {r4, r5, r6, r7, r8, r9, r10, lr}
    movge r3, r4, lsr #0x10
    orrge r4, r12, r4, lsl #16
    movge r12, r5, lsr #0x10
    orrge r5, r3, r5, lsl #16
    movge r3, r6, lsr #0x10
    orrge r6, r12, r6, lsl #16
    movge r12, r7, lsr #0x10
    orrge r7, r3, r7, lsl #16
    movge r3, r8, lsr #0x10
    orrge r8, r12, r8, lsl #16
    movge r12, r9, lsr #0x10
    orrge r9, r3, r9, lsl #16
    movge r3, r10, lsr #0x10
    orrge r10, r12, r10, lsl #16
    movge r12, lr, lsr #0x10
    orrge lr, r3, lr, lsl #16
    stmgeia r1!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subges r2, r2, #0x20
    bge @L20d54f4
    add r2, r2, #0x20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #4
@L20d5550:
    ldrge r3, [r0], #4
    orrge r12, r12, r3, lsl #16
    strge r12, [r1], #4
    movge r12, r3, lsr #0x10
    subges r2, r2, #4
    bge @L20d5550
    add r2, r2, #4
    sub r0, r0, #2
    add r2, r2, #2
    b @L20d5610
@L20d5578:
    ldr r12, [r1]
    mov r12, r12, lsl #8
    mov r12, r12, lsr #8
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #0x20
@L20d558c:
    ldmgeia r0!, {r4, r5, r6, r7, r8, r9, r10, lr}
    movge r3, r4, lsr #8
    orrge r4, r12, r4, lsl #24
    movge r12, r5, lsr #8
    orrge r5, r3, r5, lsl #24
    movge r3, r6, lsr #8
    orrge r6, r12, r6, lsl #24
    movge r12, r7, lsr #8
    orrge r7, r3, r7, lsl #24
    movge r3, r8, lsr #8
    orrge r8, r12, r8, lsl #24
    movge r12, r9, lsr #8
    orrge r9, r3, r9, lsl #24
    movge r3, r10, lsr #8
    orrge r10, r12, r10, lsl #24
    movge r12, lr, lsr #8
    orrge lr, r3, lr, lsl #24
    stmgeia r1!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subges r2, r2, #0x20
    bge @L20d558c
    add r2, r2, #0x20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #4
@L20d55e8:
    ldrge r3, [r0], #4
    orrge r12, r12, r3, lsl #24
    strge r12, [r1], #4
    movge r12, r3, lsr #8
    subges r2, r2, #4
    bge @L20d55e8
    add r2, r2, #4
    sub r0, r0, #3
    add r2, r2, #3
    b @L20d5610
@L20d5610:
    tst r2, #4
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    tst r2, #2
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    tst r2, #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    bx lr
}

// asm: overlapping byte move (src,dst,n), tail-branches into MI_CpuCopy when src>dst

asm void MI_CpuMove(void) {
    cmp r2, #0
    subnes r3, r0, r1
    bxeq lr
    bgt MI_CpuCopy
    add r1, r1, r2
    add r0, r0, r2
    cmp r2, #8
    bgt @L20d56c8
    rsb r3, r2, #8
    add pc, pc, r3, lsl #3
    mov r0, r0
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    bx lr
@L20d56c8:
    tst r0, #2
    subne r2, r2, #2
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    tst r0, #1
    subne r2, r2, #1
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    and r3, r1, #3
    bic r1, r1, #3
    cmp r3, #0
    beq @L20d5714
    cmp r3, #1
    beq @L20d5750
    cmp r3, #2
    beq @L20d57ec
    b @L20d5888
@L20d5714:
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #0x20
@L20d571c:
    ldmgedb r0!, {r4, r5, r6, r7, r8, r9, r10, lr}
    stmgedb r1!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subges r2, r2, #0x20
    bge @L20d571c
    add r2, r2, #0x20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #4
@L20d5738:
    ldrge r3, [r0, #-4]!
    strge r3, [r1, #-4]!
    subges r2, r2, #4
    bge @L20d5738
    add r2, r2, #4
    b @L20d5924
@L20d5750:
    ldr r12, [r1]
    mov r12, r12, lsr #8
    mov r12, r12, lsl #8
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #0x20
@L20d5764:
    ldmgedb r0!, {r4, r5, r6, r7, r8, r9, r10, lr}
    movge r3, lr, lsl #8
    orrge lr, r12, lr, lsr #24
    movge r12, r10, lsl #8
    orrge r10, r3, r10, lsr #24
    movge r3, r9, lsl #8
    orrge r9, r12, r9, lsr #24
    movge r12, r8, lsl #8
    orrge r8, r3, r8, lsr #24
    movge r3, r7, lsl #8
    orrge r7, r12, r7, lsr #24
    movge r12, r6, lsl #8
    orrge r6, r3, r6, lsr #24
    movge r3, r5, lsl #8
    orrge r5, r12, r5, lsr #24
    movge r12, r4, lsl #8
    orrge r4, r3, r4, lsr #24
    stmgeda r1!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subges r2, r2, #0x20
    bge @L20d5764
    add r2, r2, #0x20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #4
@L20d57c0:
    ldrge r3, [r0, #-4]!
    orrge r12, r12, r3, lsr #24
    strge r12, [r1], #-4
    movge r12, r3, lsl #8
    subges r2, r2, #4
    bge @L20d57c0
    add r2, r2, #4
    add r1, r1, #4
    add r0, r0, #3
    add r2, r2, #3
    b @L20d5924
@L20d57ec:
    ldr r12, [r1]
    mov r12, r12, lsr #0x10
    mov r12, r12, lsl #0x10
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #0x20
@L20d5800:
    ldmgedb r0!, {r4, r5, r6, r7, r8, r9, r10, lr}
    movge r3, lr, lsl #0x10
    orrge lr, r12, lr, lsr #16
    movge r12, r10, lsl #0x10
    orrge r10, r3, r10, lsr #16
    movge r3, r9, lsl #0x10
    orrge r9, r12, r9, lsr #16
    movge r12, r8, lsl #0x10
    orrge r8, r3, r8, lsr #16
    movge r3, r7, lsl #0x10
    orrge r7, r12, r7, lsr #16
    movge r12, r6, lsl #0x10
    orrge r6, r3, r6, lsr #16
    movge r3, r5, lsl #0x10
    orrge r5, r12, r5, lsr #16
    movge r12, r4, lsl #0x10
    orrge r4, r3, r4, lsr #16
    stmgeda r1!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subges r2, r2, #0x20
    bge @L20d5800
    add r2, r2, #0x20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #4
@L20d585c:
    ldrge r3, [r0, #-4]!
    orrge r12, r12, r3, lsr #16
    strge r12, [r1], #-4
    movge r12, r3, lsl #0x10
    subges r2, r2, #4
    bge @L20d585c
    add r2, r2, #4
    add r1, r1, #4
    add r0, r0, #2
    add r2, r2, #2
    b @L20d5924
@L20d5888:
    ldr r12, [r1]
    mov r12, r12, lsr #0x18
    mov r12, r12, lsl #0x18
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #0x20
@L20d589c:
    ldmgedb r0!, {r4, r5, r6, r7, r8, r9, r10, lr}
    movge r3, lr, lsl #0x18
    orrge lr, r12, lr, lsr #8
    movge r12, r10, lsl #0x18
    orrge r10, r3, r10, lsr #8
    movge r3, r9, lsl #0x18
    orrge r9, r12, r9, lsr #8
    movge r12, r8, lsl #0x18
    orrge r8, r3, r8, lsr #8
    movge r3, r7, lsl #0x18
    orrge r7, r12, r7, lsr #8
    movge r12, r6, lsl #0x18
    orrge r6, r3, r6, lsr #8
    movge r3, r5, lsl #0x18
    orrge r5, r12, r5, lsr #8
    movge r12, r4, lsl #0x18
    orrge r4, r3, r4, lsr #8
    stmgeda r1!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subges r2, r2, #0x20
    bge @L20d589c
    add r2, r2, #0x20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    subs r2, r2, #4
@L20d58f8:
    ldrge r3, [r0, #-4]!
    orrge r12, r12, r3, lsr #8
    strge r12, [r1], #-4
    movge r12, r3, lsl #0x18
    subges r2, r2, #4
    bge @L20d58f8
    add r2, r2, #4
    add r1, r1, #4
    add r0, r0, #1
    add r2, r2, #1
    b @L20d5924
@L20d5924:
    tst r2, #4
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    tst r2, #2
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    tst r2, #1
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    bx lr
}

