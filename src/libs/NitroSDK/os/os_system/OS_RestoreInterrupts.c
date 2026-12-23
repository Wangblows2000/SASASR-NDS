// asm: mrs/msr cpsr irq restore
#include <nitro/types.h>

asm u32 OS_RestoreInterrupts(u32 state) {
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
}
