// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u8 f4[1];
} UnkStruct_0207767c;

extern u8 sAossSessionId[];

void AOSS_EncryptBody(const void *src, void *dst, s32 len, void *x, void *y, const void *key, u32 keylen);

void AOSS_WriteBody(s32 mode, UnkStruct_0207767c *out, const void *src, s16 *lenp, u16 *flag, void *x) {
    if (mode == 1) {
        *flag = 1;
        AOSS_EncryptBody(src, out->f4, *lenp, x, &out->f2, sAossSessionId, 8);
        out->f0 = AOSS_HToNs(*lenp);
        *lenp = *lenp + 4;
    } else {
        AOSS_MemCpy(out, src, *lenp);
    }
}

#pragma thumb reset
