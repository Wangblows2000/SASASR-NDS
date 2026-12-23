// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x14];
    u8 *buf;
} W60Ctx_02077364;

typedef struct {
    s8 a;
    s16 b;
    s16 len;
    u8 key[8];
} W60Loc_02077364;

typedef struct {
    u8 f0;
    u8 pad1;
    u16 f2;
} W60Pkt_02077364;

extern W60Ctx_02077364 sAossState;
extern u8 sAossSessionId[];
extern char data_0210d4dc[];

void AOSS_MemSet(void *dst, s32 v, u32 n);
void AOSS_MemCpy(void *dst, const void *src, u32 n);
void *AOSS_Alloc(u32 size);
void AOSS_Free(void *p);
void AOSS_SetError(s32 code);
s16 AOSS_WriteClientInfo(void *p);
u16 AOSS_HToNs(u16 v);
void AOSS_WriteBody(s32 mode, void *out, void *src, s16 *lenp, s16 *flag, s8 *x);
s32 AOSS_ScrambleId(u8 *buf, u32 n, const char *key, u32 keylen);
void AOSS_WriteHeader(u8 *buf, u32 a, s32 b, s32 c, s32 d, s32 e, void *key);
void AOSS_SendPacket(u8 *buf, s32 len, s32 flag, void *dst);

s32 AOSS_SendInitRequest(s32 unused, const void *src, void *dst) {
    W60Loc_02077364 s;
    u8 *buf;
    W60Pkt_02077364 *pkt;
    u8 *out;

    s.a = 0;
    s.len = 0;
    s.b = 0;
    buf = sAossState.buf;
    AOSS_MemSet(buf, 0, 0x5dc);
    pkt = AOSS_Alloc(0x210);
    if (pkt == NULL) {
        AOSS_SetError(2);
        return -1;
    }
    AOSS_MemSet(pkt, 0, 0x210);
    out = buf + 0x18;
    AOSS_MemCpy(sAossSessionId, src, 8);
    AOSS_MemCpy(s.key, sAossSessionId, 8);
    s.len = AOSS_WriteClientInfo((u8 *)pkt + 4);
    if (s.len < 0) {
        AOSS_SetError(3);
        if (pkt != NULL) {
            AOSS_Free(pkt);
        }
        return -1;
    }
    pkt->f0 = 0;
    pkt->f2 = AOSS_HToNs(s.len);
    s.len += 4;
    AOSS_WriteBody(0, out, pkt, &s.len, &s.b, &s.a);
    s.b |= 0x10;
    if (AOSS_ScrambleId(s.key, 8, data_0210d4dc, 6) != 0) {
        AOSS_SetError(2);
        if (pkt != NULL) {
            AOSS_Free(pkt);
        }
        return -1;
    }
    AOSS_WriteHeader(buf, 0x1000, s.len, s.b, s.a, 0x11, s.key);
    s.len += 0x18;
    AOSS_SendPacket(buf, s.len, 0xff, dst);
    if (pkt != NULL) {
        AOSS_Free(pkt);
    }
    return 0;
}
#pragma thumb reset
