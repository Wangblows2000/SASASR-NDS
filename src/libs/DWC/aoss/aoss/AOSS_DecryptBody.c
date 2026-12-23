// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/rc4.h>

#pragma thumb on

extern u8 sAossRc4Key[];
extern u8 data_0211eade[];

void AOSS_MemCpy(void *dst, const void *src, u32 n);

s32 AOSS_DecryptBody(const u8 *src, u8 *dst, u32 len, u8 cksum, const void *iv, const void *key, u32 keylen) {
    W25Rc4 ctx;
    u8 ck;
    ctx.s = AOSS_Alloc(len);
    if (ctx.s == NULL) {
        AOSS_SetError(2);
        return -1;
    }
    AOSS_MemCpy(sAossRc4Key, iv, 2);
    AOSS_MemCpy(data_0211eade, key, keylen);
    AOSS_Rc4Init(&ctx, sAossRc4Key, keylen + 2, len);
    AOSS_Rc4Crypt(&ctx, dst, src, len);
    ck = AOSS_CalcChecksum(dst, len);
    if (ck != cksum) {
        AOSS_SetError(0x12);
        AOSS_Free(ctx.s);
        return -1;
    }
    AOSS_Free(ctx.s);
    return 0;
}

#pragma thumb reset
