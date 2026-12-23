#include <nitro/types.h>
#include "libs/NitroSDK/os/os_cache.h"

// asm: DC cache maintenance loop: mcr p15

asm void DC_StoreAll(void) {
    mov r1, #0
@1:
    mov r0, #0
@2:
    orr r2, r1, r0
    mcr p15, 0, r2, c7, c10, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt @2
    add r1, r1, #0x40000000
    cmp r1, #0
    bne @1
    bx lr
}

// asm: DC cache maintenance loop: mcr p15

asm void DC_FlushAll(void) {
    mov r12, #0
    mov r1, #0
@1:
    mov r0, #0
@2:
    orr r2, r1, r0
    mcr p15, 0, r12, c7, c10, 4
    mcr p15, 0, r2, c7, c14, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt @2
    add r1, r1, #0x40000000
    cmp r1, #0
    bne @1
    bx lr
}

// asm: cp15 data-cache invalidate range (mcr c7,c6,1)

asm void DC_InvalidateRange(void *addr, u32 size) {
    add r1, r1, r0
    bic r0, r0, #0x1f
@1:
    mcr p15, 0, r0, c7, c6, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt @1
    bx lr
}

// asm: cp15 data-cache clean range (mcr c7,c10,1)

asm void DC_StoreRange(void *addr, u32 size) {
    add r1, r1, r0
    bic r0, r0, #0x1f
@1:
    mcr p15, 0, r0, c7, c10, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt @1
    bx lr
}

// asm: DC range maintenance loop: mcr p15

asm void DC_FlushRange(void *addr, u32 size) {
    mov r12, #0
    add r1, r1, r0
    bic r0, r0, #0x1f
@1:
    mcr p15, 0, r12, c7, c10, 4
    mcr p15, 0, r0, c7, c14, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt @1
    bx lr
}

// asm: cp15 drain write buffer (mcr c7,c10,4)

asm void DC_WaitWriteBufferEmpty(void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    bx lr
}

// asm: cp15 instruction-cache invalidate all (mcr c7,c5,0)

asm void IC_InvalidateAll(void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c5, 0
    bx lr
}

// asm: cp15 instruction-cache invalidate range (mcr c7,c5,1)

asm void IC_InvalidateRange(void *addr, u32 size) {
    add r1, r1, r0
    bic r0, r0, #0x1f
@1:
    mcr p15, 0, r0, c7, c5, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt @1
    bx lr
}

