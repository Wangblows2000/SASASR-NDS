// asm: cp15 instruction-cache invalidate all (mcr c7,c5,0)
#include <nitro/types.h>

asm void func_020d755c(void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c5, 0
    bx lr
}
