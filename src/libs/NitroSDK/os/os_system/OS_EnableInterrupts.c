// asm: mrs/msr cpsr irq enable
#include <nitro/types.h>

asm u32 OS_EnableInterrupts(void) {
    mrs r0, cpsr
    bic r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}
