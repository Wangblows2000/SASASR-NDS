#include <nitro/types.h>

#pragma thumb on

extern s8 sHexDigits_md5c[];

void MD5Print(u8 *in, char *out) {
    u32 i;
    for (i = 0; i < 16; i++) {
        out[i * 2] = sHexDigits_md5c[(u32)in[i] >> 4];
        out[i * 2 + 1] = sHexDigits_md5c[in[i] % 16];
    }
    out[32] = 0;
}

#pragma thumb reset
