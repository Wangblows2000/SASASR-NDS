#include <nitro/types.h>

#pragma thumb on

u64 func_020e7ef4(u64 a, u64 b);

u32 func_020c83c4(u8 **p) {
    u8 *o;
    if (*(u8 *volatile *)p == 0) {
        return 0;
    }
    o = *p;
    return func_020e7ef4((u64)*(u32 *)(o + 0xd4) * 1000ULL, *(u16 *)(o + 0xcc));
}

#pragma thumb reset
