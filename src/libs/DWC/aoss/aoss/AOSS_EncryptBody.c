// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/rc4.h>

#pragma thumb on

extern u8 sAossRc4Key[];
extern u8 data_0211eade[];

u16 AOSS_Rand(void);
void AOSS_MemCpy(void *dst, const void *src, u32 n);

s32 AOSS_EncryptBody(const u8 *src, u8 *dst, u32 len, u8 *cksum, void *ivout, const void *key, u32 keylen) {
    W25Rc4 ctx;
    u16 iv;
    *cksum = AOSS_CalcChecksum(src, len);
    ctx.s = AOSS_Alloc(len);
    if (ctx.s == NULL) {
        return -1;
    }
    iv = AOSS_Rand();
    AOSS_MemCpy(ivout, &iv, 2);
    AOSS_MemCpy(sAossRc4Key, ivout, 2);
    AOSS_MemCpy(data_0211eade, key, keylen);
    AOSS_Rc4Init(&ctx, sAossRc4Key, keylen + 2, len);
    AOSS_Rc4Crypt(&ctx, dst, src, len);
    AOSS_Free(ctx.s);
    return 0;
}

#pragma thumb reset
