// asm: mrs cpsr read processor mode
#include <nitro/types.h>

asm u32 func_020d8460(void) {
    mrs r0, cpsr
    and r0, r0, #0x1f
    bx lr
}
