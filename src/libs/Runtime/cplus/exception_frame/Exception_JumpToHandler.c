// asm: C++ unwinder resume: reloads r4-r11 and sp from the context and jumps to the landing pad
#include <nitro/types.h>

#pragma thumb on

asm void Exception_JumpToHandler(void *ctx, void *info, u32 addr) {
    ldr r4, [r0, #0x2c]
    ldr r5, [r0, #0x30]
    ldr r6, [r0, #0x34]
    ldr r7, [r0, #0x38]
    ldr r3, [r0, #0x3c]
    mov r8, r3
    ldr r3, [r0, #0x40]
    mov r9, r3
    ldr r3, [r0, #0x44]
    mov r10, r3
    ldr r3, [r0, #0x48]
    mov r11, r3
    ldr r3, [r0, #0x5c]
    mov sp, r3
    ldr r3, [r0, #0x64]
    neg r3, r3
    add sp, r3
    bx r2
}

#pragma thumb reset
