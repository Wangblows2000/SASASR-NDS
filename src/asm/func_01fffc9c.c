// asm: reset jump: ldmia {r0-r10} register clear, bx to new entry
#include <nitro/types.h>

extern u32 data_027e0000[];
void func_01fffd68(void);

asm void func_01fffc9c(void) {
    mov ip, #0x4000000
    str ip, [ip, #0x208]
    ldr r1, =data_027e0000
    add r1, r1, #0x3fc0
    add r1, r1, #0x3c
    mov r0, #0
    str r0, [r1]
    ldr r1, =0x04000180
@wait1:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #1
    bne @wait1
    mov r0, #0x100
    strh r0, [r1]
    mov r0, #0
    ldr r3, =0x02fffd9c
    ldr r4, [r3]
    ldr r1, =0x02fffd80
    mov r2, #0x80
    bl func_01fffd68
    str r4, [r3]
    ldr r1, =0x02ffff80
    mov r2, #0x18
    bl func_01fffd68
    ldr r1, =0x02ffff98
    strh r0, [r1]
    ldr r1, =0x02ffff9c
    mov r2, #0x64
    bl func_01fffd68
    ldr r1, =0x04000180
@wait2:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #1
    beq @wait2
    mov r0, #0
    strh r0, [r1]
    ldr r3, =0x02fffe00
    ldr ip, [r3, #0x24]
    mov lr, ip
    ldr r11, =0x02ffff80
    ldmia r11, {r0-r10}
    mov r11, #0
    bx ip
}
