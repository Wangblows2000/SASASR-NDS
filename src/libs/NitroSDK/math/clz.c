// asm: count leading zeros (clz instruction)
#include <nitro/types.h>
#include "libs/NitroSDK/math/clz.h"

asm u32 MATH_CountLeadingZerosFunc(u32 x) {
    clz r0, r0
    bx lr
}
