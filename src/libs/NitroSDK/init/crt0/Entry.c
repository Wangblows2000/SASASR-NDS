// asm: crt0 entry: msr mode/stack setup, mcr p15
#include <nitro/types.h>

extern u32 OS_IRQTable[];
void init_cp15(void);
void INITi_CpuClear32(void);
void MIi_UncompressBackward(void);
void do_autoload(void);
void _fp_init(void);
void NitroStartUp(void);
void __call_static_initializers(void);
void OS_IrqHandler(void);
void NitroMain(void);

asm void Entry(void) {
    mov ip, #0x4000000
    str ip, [ip, #0x208]
@vwait:
    ldrh r0, [ip, #6]
    cmp r0, #0
    bne @vwait
    bl init_cp15
    mov r0, #0x13
    msr cpsr_c, r0
    ldr r0, =OS_IRQTable
    add r0, r0, #0x3fc0
    mov sp, r0
    mov r0, #0x12
    msr cpsr_c, r0
    ldr r0, =OS_IRQTable
    add r0, r0, #0x3fc0
    sub r0, r0, #0x40
    sub sp, r0, #4
    tst sp, #4
    subeq sp, sp, #4
    ldr r1, =0x00000800
    sub r1, r0, r1
    mov r0, #0x1f
    msr cpsr_fsxc, r0
    sub sp, r1, #4
    tst sp, #4
    subne sp, sp, #4
    mov r0, #0
    ldr r1, =OS_IRQTable
    mov r2, #0x4000
    bl INITi_CpuClear32
    mov r0, #0
    ldr r1, =0x05000000
    mov r2, #0x400
    bl INITi_CpuClear32
    mov r0, #0x200
    ldr r1, =0x07000000
    mov r2, #0x400
    bl INITi_CpuClear32
    ldr r1, =0x02000b88
    ldr r0, [r1, #0x14]
    bl MIi_UncompressBackward
    bl do_autoload
    ldr r0, =0x02000b88
    ldr r1, [r0, #0xc]
    ldr r2, [r0, #0x10]
    mov r3, r1
    mov r0, #0
@clear:
    cmp r1, r2
    strlo r0, [r1], #4
    blo @clear
    bic r1, r3, #0x1f
@flush:
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r1, c7, c5, 1
    mcr p15, 0, r1, c7, c14, 1
    add r1, r1, #0x20
    cmp r1, r2
    blt @flush
    ldr r1, =0x02ffff9c
    str r0, [r1]
    ldr r1, =OS_IRQTable
    add r1, r1, #0x3fc0
    add r1, r1, #0x3c
    ldr r0, =OS_IrqHandler
    str r0, [r1]
    bl _fp_init
    bl NitroStartUp
    bl __call_static_initializers
    ldr r1, =NitroMain
    ldr lr, =0xffff0000
    bx r1
}
