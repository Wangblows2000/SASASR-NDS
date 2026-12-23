// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 mode;
    u8 pad4[0x10];
    u8 *buf;
    u8 pad18[0x14];
    u32 f2c;
} W60Ctx_020774a8;

typedef struct {
    s8 a;
    s16 b;
    s16 len;
} W60Loc_020774a8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u32 f4;
} W60Pkt_020774a8;

extern W60Ctx_020774a8 sAossState;
extern char data_0210d4dc[];

void AOSS_MemSet(void *dst, s32 v, u32 n);
void AOSS_MemCpy(void *dst, const void *src, u32 n);
void AOSS_SetError(s32 code);
u16 AOSS_HToNs(u16 v);
u32 AOSS_HToNl(u32 v);
void AOSS_WriteBody(s32 mode, void *out, void *src, s16 *lenp, s16 *flag, s8 *x);
s32 AOSS_ScrambleId(u8 *buf, u32 n, const char *key, u32 keylen);
void AOSS_WriteHeader(u8 *buf, u32 a, s32 b, s32 c, s32 d, s32 e, void *key);
void AOSS_SendPacket(u8 *buf, s32 len, s32 flag, void *dst);

s32 AOSS_SendSecurityRequest(s32 unused, const u8 *src, void *dst) {
    u8 key[8];
    W60Pkt_020774a8 pkt;
    W60Loc_020774a8 s;
    u8 *buf;

    s.a = 0;
    s.len = 0;
    s.b = 0;
    buf = sAossState.buf;
    AOSS_MemSet(&pkt, 0, 8);
    AOSS_MemSet(buf, 0, 0x5dc);
    pkt.f0 = 2;
    pkt.f1 = 0;
    pkt.f2 = AOSS_HToNs(4);
    pkt.f4 = sAossState.f2c;
    pkt.f4 = AOSS_HToNl(pkt.f4);
    s.len = 8;
    AOSS_WriteBody(sAossState.mode, buf + 0x18, &pkt, &s.len, &s.b, &s.a);
    AOSS_MemCpy(key, src + 8, 8);
    if (AOSS_ScrambleId(key, 8, data_0210d4dc, 6) != 0) {
        AOSS_SetError(2);
        return -1;
    }
    AOSS_WriteHeader(buf, 0x2000, s.len, s.b, s.a, 0x11, key);
    s.len += 0x18;
    AOSS_SendPacket(buf, s.len, 0, dst);
    return 0;
}

#pragma thumb reset
