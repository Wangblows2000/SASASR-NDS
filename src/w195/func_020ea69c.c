#include <nitro/types.h>

const u8 *func_020e9684(const u8 *p, u32 *out);

#pragma thumb on

const u8 *func_020ea69c(const u8 *p) {
    u32 val;
    u8 flags = p[0];
    p = func_020e9684(p + 2, &val);
    if (flags & 0x40) {
        p = func_020e9684(p, &val);
    }
    return p;
}

#pragma thumb reset
