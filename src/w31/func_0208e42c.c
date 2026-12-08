#include <nitro/types.h>

#pragma thumb on

u32 func_0208e42c(u32 x) {
    return (x / 3 + (x % 3 != 0 ? 1 : 0)) * 4;
}

#pragma thumb reset
