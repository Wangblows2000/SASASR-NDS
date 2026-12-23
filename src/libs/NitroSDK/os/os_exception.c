#include <nitro/types.h>
#include "libs/NitroSDK/os/os_exception.h"
#include "libs/NitroSDK/os/os_protectionUnit.h"

typedef struct UnkStruct_021299a8 UnkStruct_021299a8;

struct UnkStruct_021299a8 { u32 debuggerHandler; u32 f4; u32 userHandler; };

#define EXCP_VECTOR ((u32 *)0x02fffd9c)

#pragma thumb on

void OS_InitException(void) {
    u32 v = *EXCP_VECTOR;
    if (v < 0x02600000 || v >= 0x02800000) {
        v = 0;
    }
    (*(UnkStruct_021299a8 *)OSi_DebuggerHandler).debuggerHandler = v;
    if (!v) {
        u32 *vec = EXCP_VECTOR;
        *vec = (u32)OSi_ExceptionHandler;
        vec = (u32 *)((u32)vec & 0xff7fffff);
        *vec = (u32)OSi_ExceptionHandler;
    }
    (*(UnkStruct_021299a8 *)OSi_DebuggerHandler).userHandler = 0;
}

#pragma thumb reset

// asm: exception/terminate handler: mrs CPSR, sp switch

asm void OSi_ExceptionHandler(void) {
    ldr r12, =OSi_DebuggerHandler
    ldr r12, [r12]
    cmp r12, #0
    movne lr, pc
    bxne r12
    ldr r12, =0x02000000
    stmdb r12!, {r0, r1, r2, r3, sp, lr}
    and r0, sp, #1
    mov sp, r12
    mrs r1, CPSR
    and r1, r1, #0x1f
    teq r1, #0x17
    bne @1
    bl OSi_GetAndDisplayContext
    b @2
@1:
    teq r1, #0x1b
    bne @2
    bl OSi_GetAndDisplayContext
@2:
    ldr r12, =OSi_DebuggerHandler
    ldr r12, [r12]
@3:
    cmp r12, #0
@4:
    beq @4
@5:
    mov r0, r0
    b @5
    ldmia sp!, {r0, r1, r2, r3, r12, lr}
    mov sp, r12
    bx lr
}

// asm: hand-written push {r0,lr} call pair (stack alignment)

asm void OSi_GetAndDisplayContext(void) {
    stmdb sp!, {r0, lr}
    bl OSi_SetExContext
    bl OSi_DisplayExContext
    ldmia sp!, {r0, lr}
    bx lr
}

// asm: exception context capture: mrs/msr CPSR/SPSR, stmia r4-r11

asm void OSi_SetExContext(void) {
    ldr r1, =OSi_ExContext
    str r0, [r1, #0x6c]
    ldr r0, [r12]
    str r0, [r1, #4]
    ldr r0, [r12, #4]
    str r0, [r1, #8]
    ldr r0, [r12, #8]
    str r0, [r1, #0xc]
    ldr r0, [r12, #0xc]
    str r0, [r1, #0x10]
    ldr r2, [r12, #0x10]
    bic r2, r2, #1
    add r0, r1, #0x14
    stmia r0, {r4-r11}
    ldr r0, [r2]
    str r0, [r1, #0x64]
    ldr r3, [r2, #4]
    str r3, [r1]
    ldr r0, [r2, #8]
    str r0, [r1, #0x34]
    ldr r0, [r2, #0xc]
    str r0, [r1, #0x40]
    mrs r0, CPSR
    orr r3, r3, #0x80
    bic r3, r3, #0x20
    msr CPSR_fsxc, r3
    str sp, [r1, #0x38]
    str lr, [r1, #0x3c]
    mrs r2, SPSR
    msr CPSR_fsxc, r0
    bx lr
}

// asm: exception handler trampoline: msr CPSR mode switch

asm void OSi_DisplayExContext(void) {
    stmfd sp!, {r3, lr}
    ldr r0, =OSi_DebuggerHandler
    ldr r0, [r0, #8]
    cmp r0, #0
    ldmeqfd sp!, {r3, pc}
    mrs r2, CPSR
    mov r0, sp
    ldr r1, =0x9f
    msr CPSR_fsxc, r1
    mov r1, sp
    mov sp, r0
    stmfd sp!, {r1, r2}
    bl OS_EnableProtectionUnit
    ldr r0, =OSi_ExContext
    ldr r1, =OSi_UserExceptionHandlerArg
    ldr r1, [r1]
    ldr r12, =OSi_UserExceptionHandler
    ldr r12, [r12]
    ldr lr, =@ret
    bx r12
@ret:
    bl OS_DisableProtectionUnit
    ldmfd sp!, {r1, r2}
    mov sp, r1
    msr CPSR_fsxc, r2
    ldmfd sp!, {r3, pc}
}

