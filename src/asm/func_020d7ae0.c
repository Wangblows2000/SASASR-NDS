// asm: mcr p15 c6 (MPU protection region 4) write
#include <nitro/types.h>

asm void func_020d7ae0(u32 region) {
    mcr p15, 0, r0, c6, c4, 0
    bx lr
}
