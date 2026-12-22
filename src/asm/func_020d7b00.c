// asm: mrc p15 c6 (MPU protection region 0) read
#include <nitro/types.h>

asm u32 func_020d7b00(void) {
    mrc p15, 0, r0, c6, c0, 0
    bx lr
}
