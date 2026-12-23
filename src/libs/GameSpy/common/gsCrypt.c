#include <nitro/types.h>
#include "libs/GameSpy/common/gsCrypt.h"
#include "libs/GameSpy/common/gsLargeInt.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/mem.h"

#pragma thumb on

void gsiCryptGenerateRandomPadding(u8 *buf, u32 n) {
    u32 i;
    Util_RandSeed(current_time());
    for (i = 0; i < n; i++) {
        buf[i] = Util_RandInt(0, 0xff) + 1;
    }
}

void gsCryptRSAEncryptBuffer(s32 p0, s32 p1, s32 p2, s32 p3) {
    gsiCryptRSAEncryptPkcs1((u8 *)p0, (const u8 *)p1, p2, (u8 *)p3);
}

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
    if (!((BOOL (*)(void *, const u8 *, u32))gsLargeIntSetFromMemoryStream)(bn, p, 0x80) || !gsLargeIntPowerMod((const gsLargeInt_t *)bn, (const gsLargeInt_t *)(key + 0x104), (const gsLargeInt_t *)key, (gsLargeInt_t *)bn) || !gsLargeIntWriteToMemoryStream((const gsLargeInt_t *)bn, out)) {
        return -1;
    }
    return 0;
}

#pragma thumb reset

