// asm: thumb OS_InitThread-style setup; link-time stack-size constants in pool (0, 0x027e01a0, no reloc)
#include <nitro/types.h>

extern u8 OSi_SystemCallbackInSwitchThread[];
extern u8 data_02129728[];
extern u8 OSi_LauncherThread[];
extern u8 OS_IRQTable[];
extern u8 data_02129874[];
extern u8 OSi_ThreadInfo[];
extern u8 OSi_IdleThread[];
extern u8 OSi_Initialized[];
void OS_SetSwitchThreadCallback();
void OSi_IdleThreadProc();
void OS_CreateThread();

#pragma thumb on

asm void OS_InitThread(void) {
    push {r4, lr}
    sub sp, #8
    ldr r0, =OSi_SystemCallbackInSwitchThread
    ldr r1, [r0, #0xc]
    cmp r1, #0
    bne @end
    mov r3, #1
    ldr r1, =data_02129728
    str r3, [r0, #0xc]
    str r1, [r0, #8]
    ldr r1, =OSi_LauncherThread
    mov r2, #0x10
    str r2, [r1, #0x70]
    mov r2, #0
    str r2, [r1, #0x6c]
    str r3, [r1, #0x64]
    str r2, [r1, #0x68]
    str r2, [r1, #0x74]
    ldr r2, =0x0
    str r1, [r0, #0x24]
    str r1, [r0, #0x20]
    cmp r2, #0
    bgt @pos
    ldr r0, =0x027e01a0
    b @have
@pos:
    mov r0, #0xfe
    ldr r1, =OS_IRQTable
    lsl r0, r0, #6
    add r1, r1, r0
    ldr r0, =0x800
    sub r0, r1, r0
@have:
    sub r3, r0, r2
    mov r0, #0xfe
    ldr r1, =OS_IRQTable
    lsl r0, r0, #6
    add r1, r1, r0
    ldr r0, =0x800
    sub r2, r1, r0
    ldr r0, =data_02129874
    ldr r1, =0xfddb597d
    str r2, [r0, #0x14]
    str r3, [r0, #0x10]
    mov r3, #0
    str r3, [r0, #0x18]
    sub r2, #8
    str r1, [r2]
    ldr r2, =0x7bf9dd5b
    ldr r1, [r0, #0x10]
    str r2, [r1]
    str r3, [r0, #0x20]
    str r3, [r0, #0x1c]
    ldr r0, =OSi_SystemCallbackInSwitchThread
    ldr r1, =OSi_ThreadInfo
    strh r3, [r0, #0x1c]
    strh r3, [r0, #0x1e]
    ldr r0, =0x02ffffa0
    str r1, [r0]
    mov r0, #0
    bl OS_SetSwitchThreadCallback
    mov r0, #0xc8
    str r0, [sp]
    mov r0, #0x1f
    ldr r4, =OSi_IdleThread
    str r0, [sp, #4]
    ldr r1, =OSi_IdleThreadProc
    ldr r3, =OSi_Initialized
    add r0, r4, #0
    mov r2, #0
    bl OS_CreateThread
    mov r0, #0x20
    str r0, [r4, #0x70]
    mov r0, #1
    str r0, [r4, #0x64]
@end:
    add sp, #8
    pop {r4, pc}
}

#pragma thumb reset
