#include <nitro/types.h>
#include "libs/NitroSDK/crypto/rc4.h"

#pragma thumb on
void CRYPTO_RC4Init(CRYPTORC4Context *ctx, const u8 *key, u32 keyLen) {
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
