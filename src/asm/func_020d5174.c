// asm: MI_CpuFill8-style hand-scheduled NitroSDK ARM (halfword RMW, bxeq exits)
#include <nitro/types.h>

asm void func_020d5174(void *dest, u8 data, u32 size) {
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
