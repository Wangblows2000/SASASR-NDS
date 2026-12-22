@ MSL soft-float double add and subtract (hand-written ARM).
@ _dadd continues in the _dsub body when the signs differ and _dsub continues in the _dadd
@ body when they do, so the pair is one TU.

    .syntax unified
    .cpu arm946e-s
    .text
    .arm
    .balign 4


    .global _dadd
    .type _dadd, %function
_dadd:
    push {r4, lr}
    eors r12, r1, r3
    eormi r3, r3, #0x80000000
    bmi .L_020e6e5c
.L_020e6b2c:
    subs r12, r0, r2
    sbcs lr, r1, r3
    bhs .L_020e6b48
    adds r2, r2, r12
    adc r3, r3, lr
    subs r0, r0, r12
    sbc r1, r1, lr
.L_020e6b48:
    mov lr, #0x80000000
    lsr r12, r1, #0x14
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    lsl r0, r0, #0xb
    lsls r4, r12, #0x15
    cmnne r4, #0x200000
    beq .L_020e6c44
    lsr r4, r3, #0x14
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    lsl r2, r2, #0xb
    lsls lr, r4, #0x15
    beq .L_020e6c8c
.L_020e6b80:
    subs r4, r12, r4
    beq .L_020e6bd8
    cmp r4, #0x20
    ble .L_020e6bbc
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    lsr r2, r3, r4
    orrne r2, r2, #1
    adds r0, r0, r2
    adcs r1, r1, #0
    blo .L_020e6c00
    b .L_020e6be4
.L_020e6bbc:
    rsb lr, r4, #0x20
    lsls lr, r2, lr
    rsb lr, r4, #0x20
    lsr r2, r2, r4
    orr r2, r2, r3, lsl lr
    lsr r3, r3, r4
    orrne r2, r2, #1
.L_020e6bd8:
    adds r0, r0, r2
    adcs r1, r1, r3
    blo .L_020e6c00
.L_020e6be4:
    add r12, r12, #1
    and r4, r0, #1
    rrxs r1, r1
    orr r0, r4, r0, rrx
    lsl lr, r12, #0x15
    cmn lr, #0x200000
    beq .L_020e6e10
.L_020e6c00:
    lsls r2, r0, #0x15
    lsr r0, r0, #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    lsr r1, r1, #0xc
    orr r1, r1, r12, lsl #20
    tst r2, #0x80000000
    popeq {r4, lr}
    bxeq lr
    lsls r2, r2, #1
    andseq r2, r0, #1
    popeq {r4, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    pop {r4, lr}
    bx lr
.L_020e6c44:
    cmp r12, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bics r12, r12, #0x800
    beq .L_020e6cb0
    orrs r4, r0, r1, lsl #1
    bne .L_020e6dec
    lsr r4, r3, #0x14
    lsl r3, r3, #0xb
    orr r3, r3, r2, lsr #21
    lsl r2, r2, #0xb
    lsls r4, r4, #0x15
    beq .L_020e6dd8
    cmn r4, #0x200000
    bne .L_020e6dd8
    orrs r4, r2, r3, lsl #1
    beq .L_020e6dd8
    b .L_020e6dec
.L_020e6c8c:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bic r12, r12, #0x800
    bics r4, r4, #0x800
    beq .L_020e6d1c
    orrs r4, r2, r3, lsl #1
    bne .L_020e6dec
    b .L_020e6dd8
.L_020e6cb0:
    orrs r4, r0, r1, lsl #1
    beq .L_020e6cf0
    mov r12, #1
    bic r1, r1, #0x80000000
    lsr r4, r3, #0x14
    lsl r3, r3, #0xb
    orr r3, r3, r2, lsr #21
    lsl r2, r2, #0xb
    lsls r4, r4, #0x15
    cmnne r4, #0x200000
    lsr r4, r4, #0x15
    orr r4, r4, lr, lsr #20
    beq .L_020e6c8c
    orr r3, r3, #0x80000000
    orr r12, r12, lr, lsr #20
    b .L_020e6b80
.L_020e6cf0:
    lsr r12, r3, #0x14
    lsl r1, r3, #0xb
    orr r1, r1, r2, lsr #21
    lsl r0, r2, #0xb
    lsls r4, r12, #0x15
    beq .L_020e6da4
    cmn r4, #0x200000
    bne .L_020e6da4
    orrs r4, r0, r1, lsl #1
    beq .L_020e6dd8
    b .L_020e6df0
.L_020e6d1c:
    orrs r4, r2, r3, lsl #1
    beq .L_020e6db4
    mov r4, #1
    bic r3, r3, #0x80000000
    cmp r1, #0
    bpl .L_020e6d40
    orr r12, r12, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b .L_020e6b80
.L_020e6d40:
    adds r0, r0, r2
    adcs r1, r1, r3
    blo .L_020e6d60
    add r12, r12, #1
    and r4, r0, #1
    rrxs r1, r1
    rrx r0, r0
    orr r0, r0, r4
.L_020e6d60:
    cmp r1, #0
    subsge r12, r12, #1
    lsls r2, r0, #0x15
    lsr r0, r0, #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    popeq {r4, lr}
    bxeq lr
    tst r2, #0x80000000
    popeq {r4, lr}
    bxeq lr
    lsls r2, r2, #1
    andseq r2, r0, #1
    popeq {r4, lr}
    bxeq lr
.L_020e6da4:
    mov r1, r3
    mov r0, r2
    pop {r4, lr}
    bx lr
.L_020e6db4:
    cmp r1, #0
    subsge r12, r12, #1
    lsr r0, r0, #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    pop {r4, lr}
    bx lr
.L_020e6dd8:
    ldr r1, .L_dadd_infinity
    orr r1, lr, r1
    mov r0, #0
    pop {r4, lr}
    bx lr
.L_020e6dec:
    mov r1, r3
.L_020e6df0:
    mvn r0, #0
    bic r1, r0, #0x80000000
    pop {r4, lr}
    bx lr
    mvn r0, #0
    bic r1, r0, #0x80000000
    pop {r4, lr}
    bx lr
.L_020e6e10:
    cmp r12, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    ldr r1, .L_dadd_infinity
    orr r1, lr, r1
    mov r0, #0
    pop {r4, lr}
    bx lr
.L_dadd_infinity:
    .word 0x7ff00000 @ literal pool: high word of infinity
    .size _dadd, . - _dadd
    @ reversed subtract: swap r1:r0 and r3:r2, then fall into _dsub
    eor r1, r1, r3
    eor r3, r1, r3
    eor r1, r1, r3
    eor r0, r0, r2
    eor r2, r0, r2
    eor r0, r0, r2

    .global _dsub
    .type _dsub, %function
_dsub:
    push {r4, lr}
    eors r12, r1, r3
    eormi r3, r3, #0x80000000
    bmi .L_020e6b2c
.L_020e6e5c:
    subs r12, r0, r2
    sbcs lr, r1, r3
    bhs .L_020e6e7c
    eor lr, lr, #0x80000000
    adds r2, r2, r12
    adc r3, r3, lr
    subs r0, r0, r12
    sbc r1, r1, lr
.L_020e6e7c:
    mov lr, #0x80000000
    lsr r12, r1, #0x14
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    lsl r0, r0, #0xb
    lsls r4, r12, #0x15
    cmnne r4, #0x200000
    beq .L_020e7080
    lsr r4, r3, #0x14
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    lsl r2, r2, #0xb
    lsls lr, r4, #0x15
    beq .L_020e70c8
.L_020e6eb4:
    subs r4, r12, r4
    beq .L_020e6f5c
    cmp r4, #0x20
    ble .L_020e6ef0
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    lsr r2, r3, r4
    orrne r2, r2, #1
    subs r0, r0, r2
    sbcs r1, r1, #0
    bmi .L_020e6f18
    b .L_020e7008
.L_020e6ef0:
    rsb lr, r4, #0x20
    lsls lr, r2, lr
    rsb lr, r4, #0x20
    lsr r2, r2, r4
    orr r2, r2, r3, lsl lr
    lsr r3, r3, r4
    orrne r2, r2, #1
    subs r0, r0, r2
    sbcs r1, r1, r3
    bpl .L_020e7008
.L_020e6f18:
    lsls r2, r0, #0x15
    lsr r0, r0, #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    lsr r1, r1, #0xc
    orr r1, r1, r12, lsl #20
    tst r2, #0x80000000
    popeq {r4, lr}
    bxeq lr
    lsls r2, r2, #1
    andseq r2, r0, #1
    popeq {r4, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    pop {r4, lr}
    bx lr
.L_020e6f5c:
    subs r0, r0, r2
    sbc r1, r1, r3
    orrs lr, r1, r0
    beq .L_020e71ec
    lsl lr, r12, #0x14
    and lr, lr, #0x80000000
    bic r12, r12, #0x800
    cmp r1, #0
    bmi .L_020e6fe4
    bne .L_020e6f94
    sub r12, r12, #0x20
    movs r1, r0
    mov r0, #0
    bmi .L_020e6fb0
.L_020e6f94:
    clz r4, r1
    lsls r1, r1, r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    lsl r0, r0, r4
    sub r12, r12, r4
.L_020e6fb0:
    cmp r12, #0
    bgt .L_020e6fec
    rsb r12, r12, #0xc
    cmp r12, #0x20
    movge r0, r1
    movge r1, #0
    subge r12, r12, #0x20
    rsb r4, r12, #0x20
    lsr r0, r0, r12
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr r12
    pop {r4, lr}
    bx lr
.L_020e6fe4:
    cmp r1, #0
    subsge r12, r12, #1
.L_020e6fec:
    lsr r0, r0, #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    pop {r4, lr}
    bx lr
.L_020e7008:
    lsl lr, r12, #0x14
    and lr, lr, #0x80000000
    bic r12, r12, #0x800
    cmp r1, #0
    bne .L_020e702c
    sub r12, r12, #0x20
    movs r1, r0
    mov r0, #0
    bmi .L_020e7048
.L_020e702c:
    clz r4, r1
    lsls r1, r1, r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    lsl r0, r0, r4
    sub r12, r12, r4
.L_020e7048:
    cmp r12, #0
    orrgt r12, r12, lr, lsr #20
    bgt .L_020e6f18
    rsb r12, r12, #0xc
    cmp r12, #0x20
    movge r0, r1
    movge r1, #0
    subge r12, r12, #0x20
    rsb r4, r12, #0x20
    lsr r0, r0, r12
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr r12
    pop {r4, lr}
    bx lr
.L_020e7080:
    cmp r12, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bics r12, r12, #0x800
    beq .L_020e70ec
    orrs r4, r0, r1, lsl #1
    bne .L_020e71c8
    lsr r4, r3, #0x14
    lsl r3, r3, #0xb
    orr r3, r3, r2, lsr #21
    lsl r2, r2, #0xb
    lsls r4, r4, #0x15
    beq .L_020e71b4
    cmn r4, #0x200000
    bne .L_020e71b4
    orrs r4, r2, r3, lsl #1
    beq .L_020e71dc
    b .L_020e71c8
.L_020e70c8:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bic r12, r12, #0x800
    bics r4, r4, #0x800
    beq .L_020e7164
    orrs r4, r2, r3, lsl #1
    bne .L_020e71c8
    b .L_020e71b4
.L_020e70ec:
    orrs r4, r0, r1, lsl #1
    beq .L_020e712c
    mov r12, #1
    bic r1, r1, #0x80000000
    lsr r4, r3, #0x14
    lsl r3, r3, #0xb
    orr r3, r3, r2, lsr #21
    lsl r2, r2, #0xb
    lsls r4, r4, #0x15
    cmnne r4, #0x200000
    lsr r4, r4, #0x15
    orr r4, r4, lr, lsr #20
    beq .L_020e70c8
    orr r3, r3, #0x80000000
    orr r12, r12, lr, lsr #20
    b .L_020e6eb4
.L_020e712c:
    lsr r12, r3, #0x14
    lsl r1, r3, #0xb
    orr r1, r1, r2, lsr #21
    lsl r0, r2, #0xb
    lsls r4, r12, #0x15
    beq .L_020e7158
    cmn r4, #0x200000
    bne .L_020e7180
    orrs r4, r0, r1, lsl #1
    bne .L_020e71cc
    b .L_020e71b4
.L_020e7158:
    orrs r4, r0, r1, lsl #1
    beq .L_020e71ec
    b .L_020e7180
.L_020e7164:
    orrs r4, r2, r3, lsl #1
    beq .L_020e7190
    mov r4, #1
    bic r3, r3, #0x80000000
    orr r12, r12, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b .L_020e6eb4
.L_020e7180:
    mov r1, r3
    mov r0, r2
    pop {r4, lr}
    bx lr
.L_020e7190:
    cmp r1, #0
    subsge r12, r12, #1
    lsr r0, r0, #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    pop {r4, lr}
    bx lr
.L_020e71b4:
    ldr r1, .L_dsub_infinity
    orr r1, lr, r1
    mov r0, #0
    pop {r4, lr}
    bx lr
.L_020e71c8:
    mov r1, r3
.L_020e71cc:
    mvn r0, #0
    bic r1, r0, #0x80000000
    pop {r4, lr}
    bx lr
.L_020e71dc:
    mvn r0, #0
    bic r1, r0, #0x80000000
    pop {r4, lr}
    bx lr
.L_020e71ec:
    mov r1, #0
    mov r0, #0
    pop {r4, lr}
    bx lr
.L_dsub_infinity:
    .word 0x7ff00000 @ literal pool: high word of infinity
    .size _dsub, . - _dsub
