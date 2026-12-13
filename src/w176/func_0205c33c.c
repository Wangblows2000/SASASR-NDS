#include <nitro/types.h>

#pragma thumb on

s32 func_0205c33c(u8 *o, u16 a, u16 b) {
    *(u16 *)(o + 0xac) = b;
    *(u16 *)(o + 0xaa) = a;
    return 0;
}

#pragma thumb reset
