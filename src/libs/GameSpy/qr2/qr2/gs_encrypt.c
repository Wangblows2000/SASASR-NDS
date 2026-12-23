#include <nitro/types.h>

#pragma thumb on

void swap_byte_qr2(u8 *a, u8 *b);

void gs_encrypt(const u8 *key, s32 keylen, u8 *data, s32 len) {
    u8 s[256];
    s16 i;
    u8 k;
    u8 j;

    for (i = 0; i < 256; i++) {
        s[i] = i;
    }
    k = 0;
    j = 0;
    for (i = 0; i < 256; i++) {
        j = (j + (s[i] + key[k])) % 256;
        k = (k + 1) % keylen;
        swap_byte_qr2(&s[i], &s[j]);
    }
    k = 0;
    j = 0;
    for (i = 0; i < len; i++) {
        k = (k + data[i] + 1) % 256;
        j = (s[k] + j) % 256;
        swap_byte_qr2(&s[k], &s[j]);
        data[i] ^= s[(u8)((s[k] + s[j]) % 256)];
    }
}

#pragma thumb reset
