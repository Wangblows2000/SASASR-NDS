#include <nitro/types.h>

#pragma thumb on

void func_0209bc0c(u8 *out, u32 *in, u32 len) {
    u32 i;
    u32 j;
    for (i = 0, j = 0; j < len; i++, j += 4) {
        out[j] = in[i];
        out[j + 1] = in[i] >> 8;
        out[j + 2] = in[i] >> 16;
        out[j + 3] = in[i] >> 24;
    }
}

#pragma thumb reset
