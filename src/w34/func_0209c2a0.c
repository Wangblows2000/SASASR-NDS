#include <nitro/types.h>

#pragma thumb on

void func_0209c2a0(const char *in, char *out, s32 n) {
    u8 buf[3];
    s32 i;
    for (i = 0; i < n; i++) {
        buf[i] = in[i];
    }
    for (; i < 3; i++) {
        buf[i] = 0;
    }
    out[0] = buf[0] >> 2;
    out[1] = ((buf[0] & 3) << 4) | (buf[1] >> 4);
    out[2] = ((buf[1] & 0xf) << 2) | (buf[2] >> 6);
    out[3] = buf[2] & 0x3f;
}

#pragma thumb reset
