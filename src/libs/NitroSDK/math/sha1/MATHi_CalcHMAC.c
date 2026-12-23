#include <nitro/types.h>

#pragma thumb on

typedef struct UnkHmac_020d0a20 {
    u32 hashLen;   /* 0x00 */
    u32 blockLen;  /* 0x04 */
    void *ctx;     /* 0x08 */
    u8 *tmp;       /* 0x0c */
    void (*init)(void *ctx);                                 /* 0x10 */
    void (*update)(void *ctx, const void *data, u32 len);    /* 0x14 */
    void (*final)(void *ctx, void *out);                     /* 0x18 */
} UnkHmac_020d0a20;

void MATHi_CalcHMAC(u8 *out, const u8 *data, u32 dataLen, const u8 *key, u32 keyLen, UnkHmac_020d0a20 *h) {
    u8 khash[0x40];
    u8 ipad[0x40];
    u8 opad[0x40];
    u32 i;

    if (out == NULL || data == NULL || dataLen == 0 || key == NULL || keyLen == 0 || h == NULL) {
        return;
    }
    if (keyLen > h->blockLen) {
        h->init(h->ctx);
        h->update(h->ctx, key, keyLen);
        key = khash;
        h->final(h->ctx, khash);
        keyLen = h->hashLen;
    }
    for (i = 0; i < keyLen; i++) {
        ipad[i] = key[i] ^ 0x36;
    }
    for (; i < h->blockLen; i++) {
        ipad[i] = 0x36;
    }
    h->init(h->ctx);
    h->update(h->ctx, ipad, h->blockLen);
    h->update(h->ctx, data, dataLen);
    h->final(h->ctx, h->tmp);
    for (i = 0; i < keyLen; i++) {
        opad[i] = key[i] ^ 0x5c;
    }
    for (; i < h->blockLen; i++) {
        opad[i] = 0x5c;
    }
    h->init(h->ctx);
    h->update(h->ctx, opad, h->blockLen);
    h->update(h->ctx, h->tmp, h->hashLen);
    h->final(h->ctx, out);
}

#pragma thumb reset
