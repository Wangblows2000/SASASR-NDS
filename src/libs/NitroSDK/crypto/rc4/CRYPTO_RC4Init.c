#include <nitro/types.h>

typedef struct {
    u8 i;
    u8 j;
    u8 pad[2];
    u8 s[256];
} UnkRc4_020dfe18;

#pragma thumb on
void CRYPTO_RC4Init(UnkRc4_020dfe18 *ctx, const u8 *key, u32 keyLen) {
    s32 n;
    u8 t;
    u8 *s;
    u8 k;
    u8 j;

    if (keyLen > 16) {
        keyLen = 16;
    }
    ctx->i = 0;
    ctx->j = 0;
    s = ctx->s;
    for (n = 0; n < 256; n++) {
        s[n] = n;
    }
    j = 0;
    k = 0;
    for (n = 0; n < 256; n++) {
        t = s[n];
        j += t + key[k];
        k++;
        if (k == (u8)keyLen) {
            k = 0;
        }
        s[n] = s[j];
        s[j] = t;
    }
}
#pragma thumb reset
