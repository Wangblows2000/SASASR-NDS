// asm: mrs/msr cpsr irq+fiq disable
#include <nitro/types.h>

asm u32 func_020d8428(void) {
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
}
