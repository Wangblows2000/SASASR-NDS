#include <nitro/types.h>

#pragma thumb on

void gsiCryptGenerateRandomPadding(u8 *buf, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
BOOL gsLargeIntSetFromMemoryStream(void *bn, const u8 *buf, u32 len);
BOOL gsLargeIntPowerMod(void *r, const void *e, const void *m, const void *a);
BOOL gsLargeIntWriteToMemoryStream(void *bn, u8 *out);

s32 gsiCryptRSAEncryptPkcs1(u8 *key, const u8 *msg, u32 len, u8 *out) {
    u8 block[0x80];
    u8 bn[0x104];
    u8 *p = block;
    u32 pad;
    if (len > 0x75) {
        return -1;
    }
    p[0] = 0;
    p[1] = 2;
    pad = 0x7d - len;
    gsiCryptGenerateRandomPadding(p + 2, pad);
    p[2 + pad] = 0;
    memcpy(p + 2 + (0x7e - len), msg, len);
    if (!gsLargeIntSetFromMemoryStream(bn, p, 0x80) || !gsLargeIntPowerMod(bn, key + 0x104, key, bn) || !gsLargeIntWriteToMemoryStream(bn, out)) {
        return -1;
    }
    return 0;
}

#pragma thumb reset
