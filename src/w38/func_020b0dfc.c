#include <nitro/types.h>

#pragma thumb on

u8 func_020b0dc4(u32 v);

void func_020b0dfc(const u8 *src, s32 len, u8 *dst) {
    u8 in[3];
    u8 out[4];
    s32 i = 0;
    s32 j;
    while (i < len) {
        for (j = 0; j <= 2; j++, i++) {
            if (i < len) {
                in[j] = *src++;
            } else {
                in[j] = 0;
            }
        }
        out[0] = in[0] >> 2;
        out[1] = ((in[0] & 3) << 4) + (in[1] >> 4);
        out[2] = ((in[1] & 0xf) << 2) + (in[2] >> 6);
        out[3] = in[2] & 0x3f;
        for (j = 0; j <= 3; j++) {
            *dst++ = func_020b0dc4(out[j]);
        }
    }
    *dst = 0;
}

#pragma thumb reset
