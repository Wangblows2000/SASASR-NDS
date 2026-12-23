// asm: atomic swap (swp instruction)
#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_swap.h"

asm u32 MI_SwapWord(u32 v, u32 *p) {
    swp r0, r0, [r1]
    bx lr
}
