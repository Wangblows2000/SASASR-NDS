// asm: IRQ dispatcher: clz bit-scan loop, ldm return, interworking bx
#include <nitro/types.h>

extern u32 data_027e0000[];
void func_01fffb10(void);

asm void func_01fffab8(void) {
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
    ldr r1, =data_027e0000
    ldr r0, [r1, r0, lsl #2]
    ldr lr, =func_01fffb10
    bx r0
}
