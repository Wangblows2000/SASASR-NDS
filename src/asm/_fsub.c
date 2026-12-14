// asm: MSL soft-float single subtract (hand-written ARM; branches into _fadd's body, emitted as a raw word)
#include <nitro/types.h>

asm void _fsub(void) {
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    dcd 0x4affff73 // bmi 0x20e87d4 (branch into neighbouring routine)
    subs r12, r0, r1
    eorlo r12, r12, #0x80000000
    sublo r0, r0, r12
    addlo r1, r1, r12
    mov r2, #0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq @L20e8b20
    mov r12, r1, lsr #0x17
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq @L20e8b60
@L20e8a3c:
    subs r12, r3, r12
    beq @L20e8a84
    rsb r2, r12, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr r12
    orrne r1, r1, #1
    subs r0, r0, r1
    bpl @L20e8ac8
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@L20e8a84:
    subs r0, r0, r1
    beq @L20e8c2c
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    cmp r3, #0
    bgt @L20e8ab8
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
@L20e8ab8:
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
@L20e8ac8:
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    cmp r3, #0
    bgt @L20e8af4
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
@L20e8af4:
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@L20e8b20:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq @L20e8b88
    movs r0, r0, lsl #1
    bne @L20e8c60
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq @L20e8c54
    cmp r12, #0xff
    blt @L20e8c54
    cmp r1, #0
    beq @L20e8c68
    b @L20e8c60
@L20e8b60:
    cmp r12, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq @L20e8bf0
@L20e8b78:
    eor r2, r2, #0x80000000
    movs r1, r1, lsl #1
    bne @L20e8c60
    b @L20e8c54
@L20e8b88:
    movs r0, r0, lsl #1
    beq @L20e8bc0
    mov r0, r0, lsr #1
    mov r3, #1
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq @L20e8bf0
    cmp r12, #0xff
    beq @L20e8b78
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b @L20e8a3c
@L20e8bc0:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #9
    ands r2, r3, #0xff
    beq @L20e8be4
    cmp r2, #0xff
    blt @L20e8c0c
    cmp r0, #0
    bne @L20e8c4c
    b @L20e8c54
@L20e8be4:
    cmp r0, #0
    beq @L20e8c2c
    b @L20e8c0c
@L20e8bf0:
    movs r1, r1, lsl #1
    beq @L20e8c14
    mov r1, r1, lsr #1
    mov r12, #1
    orr r12, r12, r2, lsr #23
    orr r3, r3, r2, lsr #23
    b @L20e8a3c
@L20e8c0c:
    mov r0, r1
    bx lr
@L20e8c14:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
@L20e8c2c:
    mov r0, #0
    bx lr
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
@L20e8c4c:
    mvn r0, #0x80000000
    bx lr
@L20e8c54:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@L20e8c60:
    mvn r0, #0x80000000
    bx lr
@L20e8c68:
    mvn r0, #0x80000000
    bx lr
}
