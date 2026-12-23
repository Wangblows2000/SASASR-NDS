@ MSL 64-bit integer divide (hand-written ARM).
@ _ll_mod: signed remainder. _ll_sdiv: signed quotient. _ll_udiv: unsigned quotient.
@ _ull_mod: unsigned remainder. All four share one shift-subtract body; bit 0 of r4 selects
@ the remainder and bit 31 a negated result. 32-bit operands go to the 32-bit divide.

    .syntax unified
    .cpu arm946e-s
    .text
    .arm
    .balign 4


    .global _ll_mod
    .type _ll_mod, %function
_ll_mod:
    push {r4, r5, r6, r7, r11, r12, lr}
    mov r4, r1
    orr r4, r4, #1
    b .L_020e7d54
    .global _ll_sdiv
_ll_sdiv:
    push {r4, r5, r6, r7, r11, r12, lr}
    eor r4, r1, r3
    asr r4, r4, #1
    lsl r4, r4, #1
.L_020e7d54:
    orrs r5, r3, r2
    bne .L_020e7d64
    pop {r4, r5, r6, r7, r11, r12, lr}
    bx lr
.L_020e7d64:
    lsr r5, r0, #0x1f
    add r5, r5, r1
    lsr r6, r2, #0x1f
    add r6, r6, r3
    orrs r6, r5, r6
    bne .L_020e7d98
    mov r1, r2
    bl _s32_div_f
    ands r4, r4, #1
    movne r0, r1
    asr r1, r0, #0x1f
    pop {r4, r5, r6, r7, r11, r12, lr}
    bx lr
.L_020e7d98:
    cmp r1, #0
    bge .L_020e7da8
    rsbs r0, r0, #0
    rsc r1, r1, #0
.L_020e7da8:
    cmp r3, #0
    bge .L_020e7db8
    rsbs r2, r2, #0
    rsc r3, r3, #0
.L_020e7db8:
    orrs r5, r1, r0
    beq .L_020e7edc
    mov r5, #0
    mov r6, #1
    cmp r3, #0
    bmi .L_020e7de4
.L_020e7dd0:
    add r5, r5, #1
    adds r2, r2, r2
    adcs r3, r3, r3
    bpl .L_020e7dd0
    add r6, r6, r5
.L_020e7de4:
    cmp r1, #0
    blt .L_020e7e04
.L_020e7dec:
    cmp r6, #1
    beq .L_020e7e04
    sub r6, r6, #1
    adds r0, r0, r0
    adcs r1, r1, r1
    bpl .L_020e7dec
.L_020e7e04:
    mov r7, #0
    mov r12, #0
    mov r11, #0
    b .L_020e7e2c
.L_020e7e14:
    orr r12, r12, #1
    subs r6, r6, #1
    beq .L_020e7e84
    adds r0, r0, r0
    adcs r1, r1, r1
    adcs r7, r7, r7
.L_020e7e2c:
    subs r0, r0, r2
    sbcs r1, r1, r3
    sbcs r7, r7, #0
    adds r12, r12, r12
    adc r11, r11, r11
    cmp r7, #0
    bge .L_020e7e14
.L_020e7e48:
    subs r6, r6, #1
    beq .L_020e7e7c
    adds r0, r0, r0
    adcs r1, r1, r1
    adc r7, r7, r7
    adds r0, r0, r2
    adcs r1, r1, r3
    adc r7, r7, #0
    adds r12, r12, r12
    adc r11, r11, r11
    cmp r7, #0
    bge .L_020e7e14
    b .L_020e7e48
.L_020e7e7c:
    adds r0, r0, r2
    adc r1, r1, r3
.L_020e7e84:
    ands r7, r4, #1
    moveq r0, r12
    moveq r1, r11
    beq .L_020e7ebc
    subs r7, r5, #0x20
    lsrge r0, r1, r7
    bge .L_020e7ee0
    rsb r7, r5, #0x20
    lsr r0, r0, r5
    orr r0, r0, r1, lsl r7
    lsr r1, r1, r5
    b .L_020e7ebc
    lsr r0, r1, r7
    mov r1, #0
.L_020e7ebc:
    cmp r4, #0
    blt .L_020e7ecc
    pop {r4, r5, r6, r7, r11, r12, lr}
    bx lr
.L_020e7ecc:
    rsbs r0, r0, #0
    rsc r1, r1, #0
    pop {r4, r5, r6, r7, r11, r12, lr}
    bx lr
.L_020e7edc:
    mov r0, #0
.L_020e7ee0:
    mov r1, #0
    cmp r4, #0
    blt .L_020e7ecc
    pop {r4, r5, r6, r7, r11, r12, lr}
    bx lr
    .size _ll_mod, . - _ll_mod

    .global _ll_udiv
    .type _ll_udiv, %function
_ll_udiv:
    push {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #0
    b .L_020e7f08
    .global _ull_mod
_ull_mod:
    push {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #1
.L_020e7f08:
    orrs r5, r3, r2
    bne .L_020e7f18
    pop {r4, r5, r6, r7, r11, r12, lr}
    bx lr
.L_020e7f18:
    orrs r5, r1, r3
    bne .L_020e7db8
    mov r1, r2
    bl .L_020e8170
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    pop {r4, r5, r6, r7, r11, r12, lr}
    bx lr
    .size _ll_udiv, . - _ll_udiv
