// asm: thumb handler registration; compares against a link-time constant pool word (0, no reloc)
#include <nitro/types.h>

extern u8 data_021141a8[];
extern u8 data_02129464[];
extern u8 data_0212946c[];
int func_020cb6b4();
void func_020d86f4();
u32 func_020d83fc();
void func_020d8410();

#pragma thumb on

asm void func_020cb724(int a, void *b, u32 c) {
    push {r4, r5, r6, lr}
    add r6, r1, #0
    add r4, r0, #0
    add r5, r2, #0
    cmp r6, #0
    beq @set
    cmp r4, #0
    bne @set
    ldr r0, =0x0
    lsl r2, r0, #5
    cmp r5, r2
    beq @chk
    cmp r5, r2
    beq @chk
    b @fail
@chk:
    ldr r0, =data_021141a8
    add r1, r6, #0
    mov r3, #1
    bl func_020cb6b4
    cmp r0, #0
    bne @set
@fail:
    bl func_020d86f4
@set:
    cmp r4, #0
    bne @alt
    ldr r4, =data_02129464
    b @go
@alt:
    ldr r4, =data_0212946c
@go:
    bl func_020d83fc
    str r6, [r4]
    str r5, [r4, #4]
    bl func_020d8410
    pop {r4, r5, r6, pc}
}

#pragma thumb reset
