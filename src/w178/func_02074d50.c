#include <nitro/types.h>

#pragma thumb on
u64 func_02074d50(const u32 *p) {
    return ((u64)p[2] << 32) | p[1];
}
#pragma thumb reset
