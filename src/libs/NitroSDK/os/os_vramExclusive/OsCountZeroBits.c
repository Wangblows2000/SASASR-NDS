// asm: clz instruction (count leading zeros), no C equivalent in mwcc dsi/1.1
#include <nitro/types.h>

asm u32 OsCountZeroBits(u32 x) {
    clz r0, r0
    bx lr
}
