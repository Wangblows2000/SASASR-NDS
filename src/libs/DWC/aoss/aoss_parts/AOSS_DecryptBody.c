// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_DecryptBody(const u8 *src, u8 *dst, u32 len, u8 cksum, const void *iv, const void *key, u32 keylen) {
    AossRc4 ctx;
    u8 ck;
    ctx.state = ((void * (*)(u32))AOSS_Alloc)(len);
    if (ctx.state == NULL) {
        AOSS_SetError(2);
        return -1;
    }
    AOSS_MemCpy((s32)sAossRc4Key, (s32)iv, 2);
    AOSS_MemCpy((s32)data_0211eade, (s32)key, keylen);
    AOSS_Rc4Init(&ctx, sAossRc4Key, keylen + 2, len);
    AOSS_Rc4Crypt(&ctx, dst, src, len);
    ck = ((u8 (*)(const u8 *, u32))AOSS_CalcChecksum)(dst, len);
    if (ck != cksum) {
        AOSS_SetError(0x12);
        AOSS_Free((s32)ctx.state);
        return -1;
    }
    AOSS_Free((s32)ctx.state);
    return 0;
}

#pragma thumb reset
