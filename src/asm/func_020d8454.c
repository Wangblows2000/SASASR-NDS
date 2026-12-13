// asm: mrs cpsr read irq bit
#include <nitro/types.h>

asm u32 func_020d8454(void) {
    mrs r0, cpsr
    and r0, r0, #0x80
    bx lr
}
