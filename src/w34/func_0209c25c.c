#include <nitro/types.h>

#pragma thumb on

void func_0209c25c(const char *in, u8 *out, s32 n) {
    if (n >= 2) {
        out[0] = (in[0] << 2) | (in[1] >> 4);
    }
    if (n >= 3) {
        out[1] = ((in[1] & 0xf) << 4) | (in[2] >> 2);
    }
    if (n >= 4) {
        out[2] = ((in[2] & 3) << 6) | in[3];
    }
}

#pragma thumb reset
