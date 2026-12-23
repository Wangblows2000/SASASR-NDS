#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_memory.h"

// asm: hand-written conditional-execution fill loop (strhlt/addlt)

asm void MIi_CpuClear16(u16 v, void *dst, s32 size) {
    mov r3, #0
@1:
    cmp r3, r2
    strlth r0, [r1, r3]
    addlt r3, r3, #2
    blt @1
    bx lr
}

// asm: hand-written conditional-execution copy loop (ldrhlt/strhlt)

asm void MIi_CpuCopy16(const void *src, void *dst, s32 size) {
    mov ip, #0
@1:
    cmp ip, r2
    ldrlth r3, [r0, ip]
    strlth r3, [r1, ip]
    addlt ip, ip, #2
    blt @1
    bx lr
}

// asm: hand-written conditional stm fill loop

asm void MIi_CpuClear32(u32 v, void *dst, s32 size) {
    add ip, r1, r2
@1:
    cmp r1, ip
    stmltia r1!, {r0}
    blt @1
    bx lr
}

// asm: hand-written conditional ldm/stm copy loop

asm void MIi_CpuCopy32(const void *src, void *dst, s32 size) {
    add ip, r1, r2
@1:
    cmp r1, ip
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt @1
    bx lr
}

// asm: hand-written conditional ldm send loop (fixed destination)

asm void MIi_CpuSend32(const void *src, volatile void *dst, s32 size) {
    add ip, r0, r2
@1:
    cmp r0, ip
    ldmltia r0!, {r2}
    strlt r2, [r1]
    blt @1
    bx lr
}

// asm: MI_CpuClearFast-style: conditional stmltia 8-reg block fill

asm void MIi_CpuClearFast(u32 data, void *dest, u32 size) {
    stmfd sp!, {r4-r9}
    add r9, r1, r2
    mov r12, r2, lsr #5
    add r12, r1, r12, lsl #5
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
@1:
    cmp r1, r12
    stmltia r1!, {r0, r2-r8}
    blt @1
@2:
    cmp r1, r9
    stmltia r1!, {r0}
    blt @2
    ldmfd sp!, {r4-r9}
    bx lr
}

// asm: MI_CpuCopyFast-style: conditional ldmltia/stmltia block copy

asm void MIi_CpuCopyFast(const void *src, void *dest, u32 size) {
    stmfd sp!, {r4-r10}
    add r10, r1, r2
    mov r12, r2, lsr #5
    add r12, r1, r12, lsl #5
@1:
    cmp r1, r12
    ldmltia r0!, {r2-r9}
    stmltia r1!, {r2-r9}
    blt @1
@2:
    cmp r1, r10
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt @2
    ldmfd sp!, {r4-r10}
    bx lr
}

// asm: ldm/stm block copy of 32 bytes

asm void MI_Copy32B(const void *src, void *dst) {
    ldmia r0!, {r2, r3, ip}
    stmia r1!, {r2, r3, ip}
    ldmia r0!, {r2, r3, ip}
    stmia r1!, {r2, r3, ip}
    ldmia r0!, {r2, r3}
    stmia r1!, {r2, r3}
    bx lr
}

// asm: ldm/stm block copy of 36 bytes

asm void MI_Copy36B(const void *src, void *dst) {
    ldmia r0!, {r2, r3, ip}
    stmia r1!, {r2, r3, ip}
    ldmia r0!, {r2, r3, ip}
    stmia r1!, {r2, r3, ip}
    ldmia r0!, {r2, r3, ip}
    stmia r1!, {r2, r3, ip}
    bx lr
}

// asm: MI_CpuFill8-style hand-scheduled NitroSDK ARM (halfword RMW, bxeq exits)

asm void MI_CpuFill8(void *dest, u8 data, u32 size) {
    cmp r2, #0
    bxeq lr
    tst r0, #1
    beq @1
    ldrh r12, [r0, #-1]
    and r12, r12, #0xff
    orr r3, r12, r1, lsl #8
    strh r3, [r0, #-1]
    add r0, r0, #1
    subs r2, r2, #1
    bxeq lr
@1:
    cmp r2, #2
    bcc @4
    orr r1, r1, r1, lsl #8
    tst r0, #2
    beq @2
    strh r1, [r0], #2
    subs r2, r2, #2
    bxeq lr
@2:
    orr r1, r1, r1, lsl #16
    bics r3, r2, #3
    beq @3
    sub r2, r2, r3
    add r12, r3, r0
@loop:
    str r1, [r0], #4
    cmp r0, r12
    bcc @loop
@3:
    tst r2, #2
    strneh r1, [r0], #2
@4:
    tst r2, #1
    bxeq lr
    ldrh r3, [r0]
    and r3, r3, #0xff00
    and r1, r1, #0xff
    orr r1, r1, r3
    strh r1, [r0]
    bx lr
}

// asm: hand-written ARM halfword-safe byte copy (VRAM-safe 8-bit copy); not compiler output

asm void MI_CpuCopy8(const void *src, void *dst, u32 size) {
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

