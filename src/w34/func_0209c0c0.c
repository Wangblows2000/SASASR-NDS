#include <nitro/types.h>

#pragma thumb on

u64 func_020d7dd8(void);
u64 func_020e7ef4(u64 a, u64 b);

u32 func_0209c0c0(u32 *out) {
    u32 t = func_020e7ef4(func_020d7dd8() << 6, 0x1ff6210);
    if (out != 0) {
        *out = t;
    }
    return t;
}

#pragma thumb reset
