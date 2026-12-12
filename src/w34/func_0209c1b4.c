#include <nitro/types.h>

#pragma thumb on

u64 func_020d7dd8(void);
u64 _ll_udiv(u64 a, u64 b);

u64 func_0209c1b4(void) {
    return _ll_udiv(func_020d7dd8() * 64000ULL, 0x82ea);
}

#pragma thumb reset
