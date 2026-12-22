// asm: clz instruction (count leading zeros), no C equivalent in mwcc dsi/1.1
#include <nitro/types.h>

asm u32 func_020d85d0(u32 x) {
    clz r0, r0
    bx lr
}
