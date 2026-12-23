#include <nitro/types.h>
#include "libs/NitroSDK/math/clz.h"

u32 MATH_CountLeadingZerosFunc(u32 x) {
    return x != 0 ? __builtin_clz(x) : 32;
}
