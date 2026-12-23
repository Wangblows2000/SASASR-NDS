// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct W60Ctx_02077364 W60Ctx_02077364;
typedef struct W60Loc_02077364 W60Loc_02077364;

struct W60Ctx_02077364 {
    u8 pad[0x14];
    u8 *buf;
};

struct W60Loc_02077364 {
    s8 a;
    s16 b;
    s16 len;
    u8 key[8];
};

#pragma thumb on

s32 AOSS_SendInitRequest(s32 unused, const void *src, void *dst) {
    W60Loc_02077364 s;
    u8 *buf;
    SOCSockAddrIn *pkt;
    u8 *out;

    s.a = 0;
    s.len = 0;
    s.b = 0;
    buf = (*(W60Ctx_02077364 *)&sAossState).buf;
    ((void (*)(void *, s32, u32))AOSS_MemSet)(buf, 0, 0x5dc);
    pkt = ((void * (*)(u32))AOSS_Alloc)(0x210);
    if (pkt == NULL) {
        AOSS_SetError(2);
        return -1;
    }
    ((void (*)(void *, s32, u32))AOSS_MemSet)(pkt, 0, 0x210);
    out = buf + 0x18;
    AOSS_MemCpy((s32)sAossSessionId, (s32)src, 8);
    AOSS_MemCpy((s32)s.key, (s32)sAossSessionId, 8);
    s.len = AOSS_WriteClientInfo((u8 *)pkt + 4);
    if (s.len < 0) {
        AOSS_SetError(3);
        if (pkt != NULL) {
            AOSS_Free((s32)pkt);
        }
        return -1;
    }
    pkt->len = 0;
    pkt->port = ((u16 (*)(u16))AOSS_HToNs)(s.len);
    s.len += 4;
    AOSS_WriteBody(0, (AossCipherBody *)out, pkt, &s.len, &s.b, &s.a);
    s.b |= 0x10;
    if (AOSS_ScrambleId(s.key, 8, data_0210d4dc, 6) != 0) {
        AOSS_SetError(2);
        if (pkt != NULL) {
            AOSS_Free((s32)pkt);
        }
        return -1;
    }
    AOSS_WriteHeader((AossPacketHeader *)buf, 0x1000, s.len, s.b, s.a, 0x11, s.key);
    s.len += 0x18;
    AOSS_SendPacket(buf, s.len, 0xff, dst);
    if (pkt != NULL) {
        AOSS_Free((s32)pkt);
    }
    return 0;
}
#pragma thumb reset
