// asm: mcr p15 c6 (MPU protection region 5) write
#include <nitro/types.h>

asm void func_020d7ae8(u32 region) {
    mcr p15, 0, r0, c6, c5, 0
    bx lr
}
