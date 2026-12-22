// asm: mrc p15 c6 (protection region 6) read
#include <nitro/types.h>

asm u32 func_020d7b30(void) {
    mrc p15, 0, r0, c6, c6, 0
    bx lr
}
