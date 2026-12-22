// asm: atomic swap (swp instruction)
#include <nitro/types.h>

asm u32 func_020d596c(u32 v, u32 *p) {
    swp r0, r0, [r1]
    bx lr
}
