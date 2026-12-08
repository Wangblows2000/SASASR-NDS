#include <nitro/types.h>

#pragma thumb on

void func_0209bc3c(u32 *out, const u8 *in, u32 len) {
    u32 i;
    u32 j;
    for (i = 0, j = 0; j < len; i++, j += 4) {
        out[i] = (u32)in[j] | ((u32)in[j + 1] << 8) | ((u32)in[j + 2] << 16) | ((u32)in[j + 3] << 24);
    }
}

#pragma thumb reset
