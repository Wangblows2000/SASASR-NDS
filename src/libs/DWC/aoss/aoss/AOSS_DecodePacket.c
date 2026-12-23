// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 len;      /* 0x00 */
    u16 f2;       /* 0x02 */
    u8 data[4];   /* 0x04 */
} W60Body_02076d50;

typedef struct {
    u8 pad0[6];
    u16 f6;       /* 0x06 */
    u8 pad8[2];
    u16 fa;       /* 0x0a */
    u16 fc;       /* 0x0c */
    u8 fe;        /* 0x0e */
    u8 padf;
    u8 f10[8];    /* 0x10 */
    W60Body_02076d50 body;  /* 0x18 */
} W60Msg_02076d50;

extern char data_0210d4dc[];
extern u8 sAossSessionId[];
void AOSS_MemCpy(void *dst, const void *src, u32 n);
u32 AOSS_StrLen(const char *s);
s32 AOSS_ScrambleId(u8 *key, u32 n, const char *s, u32 len);
void AOSS_SetError(s32 err);
u32 AOSS_NToHs(u16 v);
s32 AOSS_CheckSessionMac(u32 v, u8 *key);
void *AOSS_Alloc(u32 size);
s32 AOSS_DecryptBody(u8 *src, void *dst, u32 n, u8 k, u16 *p, u8 *q, u32 m);
void AOSS_Free(void *p);
s32 AOSS_GetError(void);
u16 AOSS_HToNs(u16 v);

s32 AOSS_DecodePacket(W60Msg_02076d50 *o) {
    W60Body_02076d50 *b;
    u8 key[8];
    u32 n;
    void *buf;
    s32 r;

    b = &o->body;
    AOSS_MemCpy(key, o->f10, 8);
    if (AOSS_ScrambleId(key, 8, data_0210d4dc, AOSS_StrLen(data_0210d4dc)) == -1) {
        AOSS_SetError(2);
        return -100;
    }
    r = AOSS_CheckSessionMac(AOSS_NToHs(o->f6), key);
    if (r != 0) {
        return r;
    }
    if (AOSS_NToHs(o->f6) == 0x1000) {
        AOSS_MemCpy(sAossSessionId, key, 8);
    }
    if (!(AOSS_NToHs(o->fc) & 0xf)) {
        return 0;
    }
    n = AOSS_NToHs(b->len);
    buf = AOSS_Alloc(n);
    if (buf == NULL) {
        AOSS_SetError(2);
        return 100;
    }
    if (AOSS_DecryptBody(b->data, buf, n, o->fe, &b->f2, sAossSessionId, 8) < 0) {
        AOSS_Free(buf);
        if (AOSS_GetError() == 2) {
            return 100;
        }
        return 200;
    }
    AOSS_MemCpy(b, buf, n);
    o->fa = AOSS_HToNs(n);
    AOSS_Free(buf);
    return 0;
}

#pragma thumb reset
