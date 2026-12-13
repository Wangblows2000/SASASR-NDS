// asm: mcr p15 c7 wait-for-interrupt
#include <nitro/types.h>

asm void func_020d871c(void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c0, 4
    bx lr
}
