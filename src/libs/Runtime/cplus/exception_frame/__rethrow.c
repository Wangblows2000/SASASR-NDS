// asm: C++ unwinder entry: saves r4-r11, sp and lr into a context on the stack and never returns
#include <nitro/types.h>

#pragma thumb on

void Exception_HandleThrow(void *ctx);

asm void __rethrow(void) {
    mov r0, sp
    mov r1, #0x70
    neg r1, r1
    add sp, r1
    str r4, [sp, #0x2c]
    str r5, [sp, #0x30]
    str r6, [sp, #0x34]
    str r7, [sp, #0x38]
    mov r1, r8
    str r1, [sp, #0x3c]
    mov r1, r9
    str r1, [sp, #0x40]
    mov r1, r10
    str r1, [sp, #0x44]
    mov r1, r11
    str r1, [sp, #0x48]
    str r0, [sp, #0x14]
    str r0, [sp, #0x5c]
    mov r0, lr
    str r0, [sp, #0x10]
    mov r0, #0
    str r0, [sp, #0]
    str r0, [sp, #4]
    str r0, [sp, #8]
    mov r0, sp
    bl Exception_HandleThrow
}

#pragma thumb reset
