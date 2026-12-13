// asm: thumb OS_InitThread-style setup; link-time stack-size constants in pool (0, 0x027e01a0, no reloc)
#include <nitro/types.h>

extern u8 data_02129708[];
extern u8 data_02129728[];
extern u8 data_021297f4[];
extern u8 data_027e0000[];
extern u8 data_02129874[];
extern u8 data_02129724[];
extern u8 data_02129734[];
extern u8 data_0212997c[];
void func_020d6f50();
void func_020d6f6c();
void func_020d6b04();

#pragma thumb on

asm void func_020d6a20(void) {
    push {r4, lr}
    sub sp, #8
    ldr r0, =data_02129708
    ldr r1, [r0, #0xc]
    cmp r1, #0
    bne @end
    mov r3, #1
    ldr r1, =data_02129728
    str r3, [r0, #0xc]
    str r1, [r0, #8]
    ldr r1, =data_021297f4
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
    ldr r1, =data_027e0000
    lsl r0, r0, #6
    add r1, r1, r0
    ldr r0, =0x800
    sub r0, r1, r0
@have:
    sub r3, r0, r2
    mov r0, #0xfe
    ldr r1, =data_027e0000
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
    ldr r0, =data_02129708
    ldr r1, =data_02129724
    strh r3, [r0, #0x1c]
    strh r3, [r0, #0x1e]
    ldr r0, =0x02ffffa0
    str r1, [r0]
    mov r0, #0
    bl func_020d6f50
    mov r0, #0xc8
    str r0, [sp]
    mov r0, #0x1f
    ldr r4, =data_02129734
    str r0, [sp, #4]
    ldr r1, =func_020d6f6c
    ldr r3, =data_0212997c
    add r0, r4, #0
    mov r2, #0
    bl func_020d6b04
    mov r0, #0x20
    str r0, [r4, #0x70]
    mov r0, #1
    str r0, [r4, #0x64]
@end:
    add sp, #8
    pop {r4, pc}
}

#pragma thumb reset
