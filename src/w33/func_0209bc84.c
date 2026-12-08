#include <nitro/types.h>

#pragma thumb on

extern s8 data_020fdf34[];

void func_0209bc84(u8 *in, char *out) {
    u32 i;
    for (i = 0; i < 16; i++) {
        out[i * 2] = data_020fdf34[(u32)in[i] >> 4];
        out[i * 2 + 1] = data_020fdf34[in[i] % 16];
    }
    out[32] = 0;
}

#pragma thumb reset
