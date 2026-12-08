#include <nitro/types.h>

#pragma thumb on

u64 func_020d7dd8(void);
u64 func_020e7ef4(u64 a, u64 b);

u64 func_0209c1b4(void) {
    return func_020e7ef4(func_020d7dd8() * 64000ULL, 0x82ea);
}

#pragma thumb reset
