// asm: exception handler trampoline: msr CPSR mode switch
#include <nitro/types.h>

extern u8 OSi_DebuggerHandler[];
extern u8 OSi_ExContext[];
extern u8 OSi_UserExceptionHandlerArg[];
extern u8 OSi_UserExceptionHandler[];
void OS_EnableProtectionUnit(void);
void OS_DisableProtectionUnit(void);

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
