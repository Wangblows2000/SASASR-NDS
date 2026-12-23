// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_DecodePacket(W60Msg_02076d50 *o) {
    W60Body_02076d50 *b;
    u8 key[8];
    u32 n;
    void *buf;
    s32 r;

    b = &o->body;
    ((void (*)(void *, const void *, u32))AOSS_MemCpy)(key, o->f10, 8);
    if (AOSS_ScrambleId(key, 8, data_0210d4dc, AOSS_StrLen(data_0210d4dc)) == -1) {
        AOSS_SetError(2);
        return -100;
    }
    r = AOSS_CheckSessionMac(AOSS_NToHs(o->f6), key);
    if (r != 0) {
        return r;
    }
    if (AOSS_NToHs(o->f6) == 0x1000) {
        ((void (*)(void *, const void *, u32))AOSS_MemCpy)(sAossSessionId, key, 8);
    }
    if (!(AOSS_NToHs(o->fc) & 0xf)) {
        return 0;
    }
    n = AOSS_NToHs(b->len);
    buf = ((void * (*)(u32))AOSS_Alloc)(n);
    if (buf == NULL) {
        AOSS_SetError(2);
        return 100;
    }
    if (AOSS_DecryptBody(b->data, buf, n, o->fe, &b->f2, sAossSessionId, 8) < 0) {
        AOSS_Free((s32)buf);
        if (AOSS_GetError() == 2) {
            return 100;
        }
        return 200;
    }
    ((void (*)(void *, const void *, u32))AOSS_MemCpy)(b, buf, n);
    o->fa = ((u16 (*)(u16))AOSS_HToNs)(n);
    AOSS_Free((s32)buf);
    return 0;
}

#pragma thumb reset
