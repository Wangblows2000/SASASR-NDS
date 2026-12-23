// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_EncryptBody(const u8 *src, u8 *dst, u32 len, u8 *cksum, void *ivout, const void *key, u32 keylen) {
    AossRc4 ctx;
    u16 iv;
    *cksum = AOSS_CalcChecksum((s32)src, len);
    ctx.state = ((void * (*)(u32))AOSS_Alloc)(len);
    if (ctx.state == NULL) {
        return -1;
    }
    iv = AOSS_Rand();
    ((void (*)(void *, const void *, u32))AOSS_MemCpy)(ivout, &iv, 2);
    ((void (*)(void *, const void *, u32))AOSS_MemCpy)(sAossRc4Key, ivout, 2);
    ((void (*)(void *, const void *, u32))AOSS_MemCpy)(data_0211eade, key, keylen);
    AOSS_Rc4Init(&ctx, sAossRc4Key, keylen + 2, len);
    AOSS_Rc4Crypt(&ctx, dst, src, len);
    AOSS_Free((s32)ctx.state);
    return 0;
}

#pragma thumb reset
