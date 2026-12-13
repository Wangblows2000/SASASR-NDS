#include <nitro/types.h>

#pragma thumb on
u64 func_02074d34(const u32 *p) {
    return ((u64)(p[0] & 0x7ff) << 32) | p[1];
}
#pragma thumb reset
