#include <nitro/types.h>
#include "libs/NitroSDK/os/os_irqHandler.h"
#include "engine/Graphics/Display.h"
#include "game/Menu/ScriptNetwork.h"
#include "libs/NitroSDK/cp/cp_context.h"
#include "libs/NitroWiFi/CPS/network.h"

// asm: IRQ dispatcher: clz bit-scan loop, ldm return, interworking bx

asm void OS_IrqHandler(void) {
    stmdb sp!, {lr}
    mov ip, #0x4000000
    add ip, ip, #0x210
    ldr r1, [ip, #-8]
    cmp r1, #0
    ldmeqia sp!, {pc}
    ldmia ip, {r1, r2}
    ands r1, r1, r2
    ldmeqia sp!, {pc}
    mov r3, #0x80000000
@1:
    clz r0, r1
    bics r1, r1, r3, lsr r0
    bne @1
    mov r1, r3, lsr r0
    str r1, [ip, #4]
    rsbs r0, r0, #0x1f
    ldr r1, =OS_IRQTable
    ldr r0, [r1, r0, lsl #2]
    ldr lr, =OS_IrqHandler_ThreadSwitch
    bx r0
}

// asm: IRQ thread context switch: msr/mrs, stm/ldm ^ user regs

asm void OS_IrqHandler_ThreadSwitch(void) {
    ldr ip, =data_027e018c+4
    mov r3, #0
    ldr ip, [ip]
    mov r2, #1
    cmp ip, #0
    beq @check
@wake:
    str r2, [ip, #0x64]
    str r3, [ip, #0x78]
    str r3, [ip, #0x7c]
    ldr r0, [ip, #0x80]
    str r3, [ip, #0x80]
    mov ip, r0
    cmp ip, #0
    bne @wake
    ldr ip, =data_027e018c+4
    str r3, [ip]
    str r3, [ip, #4]
    ldr ip, =OSi_ThreadInfo
    mov r1, #1
    strh r1, [ip]
@check:
    ldr ip, =OSi_ThreadInfo
    ldrh r1, [ip]
    cmp r1, #0
    ldreq pc, [sp], #4
    mov r1, #0
    strh r1, [ip]
    mov r3, #0xd2
    msr cpsr_c, r3
    add r2, ip, #8
    ldr r1, [r2]
@find:
    cmp r1, #0
    ldrneh r0, [r1, #0x64]
    cmpne r0, #1
    ldrne r1, [r1, #0x68]
    bne @find
    cmp r1, #0
    bne @found
@out:
    mov r3, #0x92
    msr cpsr_c, r3
    ldr pc, [sp], #4
@found:
    ldr r0, [ip, #4]
    cmp r1, r0
    beq @out
    ldr r3, [ip, #0xc]
    cmp r3, #0
    beq @nocb
    stmdb sp!, {r0, r1, ip}
    mov lr, pc
    bx r3
    ldmia sp!, {r0, r1, ip}
@nocb:
    str r1, [ip, #4]
    mrs r2, spsr
    str r2, [r0, #0]!
    stmdb sp!, {r0, r1}
    add r0, r0, #0
    add r0, r0, #0x48
    ldr r1, =CP_SaveContext
    blx r1
    ldmia sp!, {r0, r1}
    ldmib sp!, {r2, r3}
    stmib r0!, {r2, r3}
    ldmib sp!, {r2, r3, ip, lr}
    stmib r0, {r2-r14}^
    add r0, r0, #0x34
    stmib r0!, {lr}
    mov r3, #0xd3
    msr cpsr_c, r3
    stmib r0!, {sp}
    stmdb sp!, {r1}
    add r0, r1, #0
    add r0, r0, #0x48
    ldr r1, =CPi_RestoreContext
    blx r1
    ldmia sp!, {r1}
    ldr sp, [r1, #0x44]
    mov r3, #0xd2
    msr cpsr_c, r3
    ldr r2, [r1, #0]!
    msr spsr_fc, r2
    ldr lr, [r1, #0x40]
    ldmib r1, {r0-r14}^
    nop
    stmda sp!, {r0-r3, ip, lr}
    ldmia sp!, {pc}
}

