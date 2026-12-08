// asm: exception handler trampoline: msr CPSR mode switch
#include <nitro/types.h>

extern u8 data_021299a8[];
extern u8 data_021299d4[];
extern u8 data_021299ac[];
extern u8 data_021299b0[];
void func_020d7a10(void);
void func_020d7a20(void);

asm void func_020d7cb4(void) {
    stmfd sp!, {r3, lr}
    ldr r0, =data_021299a8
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
    bl func_020d7a10
    ldr r0, =data_021299d4
    ldr r1, =data_021299ac
    ldr r1, [r1]
    ldr r12, =data_021299b0
    ldr r12, [r12]
    ldr lr, =@ret
    bx r12
@ret:
    bl func_020d7a20
    ldmfd sp!, {r1, r2}
    mov sp, r1
    msr CPSR_fsxc, r2
    ldmfd sp!, {r3, pc}
}
