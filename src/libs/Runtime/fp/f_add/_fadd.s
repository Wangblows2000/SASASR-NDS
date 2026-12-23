@ MSL soft-float single add and subtract (hand-written ARM).
@ _fadd continues in the _fsub body when the signs differ and _fsub continues in the _fadd
@ body when they do, so the pair is one TU.

    .syntax unified
    .cpu arm946e-s
    .text
    .arm
    .balign 4


    .global _fadd
    .type _fadd, %function
_fadd:
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi .L_020e8a04
.L_020e87d4:
    subs r12, r0, r1
    sublo r0, r0, r12
    addlo r1, r1, r12
    mov r2, #0x80000000
    lsr r3, r0, #0x17
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq .L_020e8868
    lsr r12, r1, #0x17
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq .L_020e88a8
.L_020e8808:
    subs r12, r3, r12
    beq .L_020e8820
    rsb r2, r12, #0x20
    lsls r2, r1, r2
    lsr r1, r1, r12
    orrne r1, r1, #1
.L_020e8820:
    adds r0, r0, r1
    blo .L_020e8840
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r3, r3, #1
    and r2, r3, #0xff
    cmp r2, #0xff
    beq .L_020e89b0
.L_020e8840:
    ands r1, r0, #0xff
    add r0, r0, r0
    lsr r0, r0, #9
    orr r0, r0, r3, lsl #23
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andseq r1, r0, #1
    addne r0, r0, #1
    bx lr
.L_020e8868:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq .L_020e88cc
    lsls r0, r0, #1
    bne .L_020e89dc
    lsr r12, r1, #0x17
    lsl r1, r1, #9
    ands r12, r12, #0xff
    beq .L_020e89d0
    cmp r12, #0xff
    blt .L_020e89d0
    cmp r1, #0
    beq .L_020e89d0
    b .L_020e89dc
.L_020e88a8:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq .L_020e8928
.L_020e88c0:
    lsls r1, r1, #1
    bne .L_020e89dc
    b .L_020e89d0
.L_020e88cc:
    lsls r0, r0, #1
    beq .L_020e8904
    mov r3, #1
    lsr r0, r0, #1
    lsr r12, r1, #0x17
    lsl r1, r1, #8
    ands r12, r12, #0xff
    beq .L_020e8928
    cmp r12, #0xff
    beq .L_020e88c0
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b .L_020e8808
.L_020e8904:
    lsr r3, r1, #0x17
    lsl r0, r1, #9
    ands r3, r3, #0xff
    beq .L_020e8990
    cmp r3, #0xff
    blt .L_020e8990
    cmp r0, #0
    beq .L_020e89d0
    b .L_020e89c8
.L_020e8928:
    lsls r1, r1, #1
    beq .L_020e8998
    lsr r1, r1, #1
    mov r12, #1
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    cmp r0, #0
    bmi .L_020e8808
    adds r0, r0, r1
    blo .L_020e895c
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r12, r12, #1
.L_020e895c:
    cmp r0, #0
    subge r12, r12, #1
    ands r1, r0, #0xff
    add r0, r0, r0
    lsr r0, r0, #9
    orr r0, r0, r12, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andseq r1, r0, #1
    addne r0, r0, #1
    bx lr
.L_020e8990:
    mov r0, r1
    bx lr
.L_020e8998:
    cmp r0, #0
    subsge r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L_020e89b0:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_020e89c8:
    mvn r0, #0x80000000
    bx lr
.L_020e89d0:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_020e89dc:
    mvn r0, #0x80000000
    bx lr
    .size _fadd, . - _fadd

    .global func_020e89e4
    .type func_020e89e4, %function
func_020e89e4:
    mvn r0, #0x80000000
    bx lr
    .size func_020e89e4, . - func_020e89e4
    @ reversed subtract: swap r0 and r1, then fall into _fsub
    eor r0, r0, r1
    eor r1, r0, r1
    eor r0, r0, r1

    .global _fsub
    .type _fsub, %function
_fsub:
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi .L_020e87d4
.L_020e8a04:
    subs r12, r0, r1
    eorlo r12, r12, #0x80000000
    sublo r0, r0, r12
    addlo r1, r1, r12
    mov r2, #0x80000000
    lsr r3, r0, #0x17
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq .L_020e8b20
    lsr r12, r1, #0x17
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq .L_020e8b60
.L_020e8a3c:
    subs r12, r3, r12
    beq .L_020e8a84
    rsb r2, r12, #0x20
    lsls r2, r1, r2
    lsr r1, r1, r12
    orrne r1, r1, #1
    subs r0, r0, r1
    bpl .L_020e8ac8
    ands r1, r0, #0xff
    add r0, r0, r0
    lsr r0, r0, #9
    orr r0, r0, r3, lsl #23
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andseq r1, r0, #1
    addne r0, r0, #1
    bx lr
.L_020e8a84:
    subs r0, r0, r1
    beq .L_020e8c2c
    lsl r2, r3, #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    lsls r0, r0, r12
    sub r3, r3, r12
    cmp r3, #0
    bgt .L_020e8ab8
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
.L_020e8ab8:
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L_020e8ac8:
    lsl r2, r3, #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    lsls r0, r0, r12
    sub r3, r3, r12
    cmp r3, #0
    bgt .L_020e8af4
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
.L_020e8af4:
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andseq r1, r0, #1
    addne r0, r0, #1
    bx lr
.L_020e8b20:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq .L_020e8b88
    lsls r0, r0, #1
    bne .L_020e8c60
    lsr r12, r1, #0x17
    lsl r1, r1, #9
    ands r12, r12, #0xff
    beq .L_020e8c54
    cmp r12, #0xff
    blt .L_020e8c54
    cmp r1, #0
    beq .L_020e8c68
    b .L_020e8c60
.L_020e8b60:
    cmp r12, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq .L_020e8bf0
.L_020e8b78:
    eor r2, r2, #0x80000000
    lsls r1, r1, #1
    bne .L_020e8c60
    b .L_020e8c54
.L_020e8b88:
    lsls r0, r0, #1
    beq .L_020e8bc0
    lsr r0, r0, #1
    mov r3, #1
    lsr r12, r1, #0x17
    lsl r1, r1, #8
    ands r12, r12, #0xff
    beq .L_020e8bf0
    cmp r12, #0xff
    beq .L_020e8b78
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b .L_020e8a3c
.L_020e8bc0:
    lsr r3, r1, #0x17
    lsl r0, r1, #9
    ands r2, r3, #0xff
    beq .L_020e8be4
    cmp r2, #0xff
    blt .L_020e8c0c
    cmp r0, #0
    bne .L_020e8c4c
    b .L_020e8c54
.L_020e8be4:
    cmp r0, #0
    beq .L_020e8c2c
    b .L_020e8c0c
.L_020e8bf0:
    lsls r1, r1, #1
    beq .L_020e8c14
    lsr r1, r1, #1
    mov r12, #1
    orr r12, r12, r2, lsr #23
    orr r3, r3, r2, lsr #23
    b .L_020e8a3c
.L_020e8c0c:
    mov r0, r1
    bx lr
.L_020e8c14:
    cmp r0, #0
    subsge r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L_020e8c2c:
    mov r0, #0
    bx lr
    cmp r0, #0
    subsge r3, r3, #1
    add r0, r0, r0
    lsr r0, r0, #9
    orr r0, r0, r3, lsl #23
    bx lr
.L_020e8c4c:
    mvn r0, #0x80000000
    bx lr
.L_020e8c54:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_020e8c60:
    mvn r0, #0x80000000
    bx lr
.L_020e8c68:
    mvn r0, #0x80000000
    bx lr
    .size _fsub, . - _fsub
