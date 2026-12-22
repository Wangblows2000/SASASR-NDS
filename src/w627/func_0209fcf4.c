#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210f7cc[];
extern char data_0210f80c[];
extern u32 data_020fdfb4;

typedef struct {
    u8 b[4];
} UnkTime_0209fcf4;

typedef struct {
    u8 b[28];
} UnkRand_0209fcf4;

typedef struct UnkHello_0209fcf4 {
    u8 type;                /* 0x00 */
    u8 verMaj;              /* 0x01 */
    u8 verMin;              /* 0x02 */
    u8 len[2];              /* 0x03 */
    u8 hsType;              /* 0x05 */
    u8 hsLen[3];            /* 0x06 */
    u8 cverMaj;             /* 0x09 */
    u8 cverMin;             /* 0x0a */
    UnkTime_0209fcf4 time;  /* 0x0b */
    UnkRand_0209fcf4 rnd;   /* 0x0f */
    u8 sidLen;              /* 0x2b */
    u16 csLen;              /* 0x2c */
    u16 cs;                 /* 0x2e */
    u8 compLen;             /* 0x30 */
    u8 comp;                /* 0x31 */
} UnkHello_0209fcf4;

typedef struct UnkSsl_0209fcf4 {
    u8 pad0[0x5a4];
    u8 md5[0x58];           /* 0x5a4 */
    u8 sha1[0x68];          /* 0x5fc */
    u8 rndA[32];            /* 0x664 */
    UnkTime_0209fcf4 time;  /* 0x684 */
    UnkRand_0209fcf4 rnd;   /* 0x688 */
    u8 pre[48];             /* 0x6a4 */
    u8 master[48];          /* 0x6d4 */
} UnkSsl_0209fcf4;

typedef struct UnkHolder_0209fcf4 {
    UnkSsl_0209fcf4 *ssl;   /* 0x00 */
    s32 unk4;               /* 0x04 */
    s32 unk8;               /* 0x08 */
    s32 unkC;               /* 0x0c */
} UnkHolder_0209fcf4;

typedef struct UnkConn_0209fcf4 {
    u8 pad0[0x54];
    W34GBuf send;           /* 0x54 */
} UnkConn_0209fcf4;

void *func_0209c67c(u32 size);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void func_020e12e0(void *dst, s32 c, u32 n);
void func_0209b2d0(void *ctx);
void func_0209b2f8(void *ctx, const u8 *in, u32 len);
void func_0209d9ac(void *ctx);
s32 func_0209da4c(void *ctx, const u8 *msg, u32 len);
void func_0209f840(void *dst, u32 v, u32 n);
u32 func_0209c198(void);
void func_0209c228(u32 seed);
s32 func_0209c244(s32 lo, s32 hi);
void *__memcpy(void *, const void *, unsigned long);
BOOL func_0209ebc0(W34GBuf *b, const char *s, s32 n);

s32 func_0209fcf4(UnkConn_0209fcf4 *c, UnkHolder_0209fcf4 *h) {
    s32 i;
    UnkSsl_0209fcf4 *ssl;
    UnkHello_0209fcf4 rec;
    u16 v;
    if ((u32)(c->send.cap - c->send.len) < 0x32) {
        return 2;
    }
    h->ssl = func_0209c67c(0x704);
    if (h->ssl == NULL) {
        func_0209c578(8, 2, 2, data_0210f7cc, 0x704);
        return 3;
    }
    func_020e12e0(h->ssl, 0, 0x704);
    ssl = h->ssl;
    h->unk8 = 1;
    h->unkC = 0;
    func_0209b2d0(ssl->md5);
    func_0209d9ac(ssl->sha1);
    rec.type = 0x16;
    rec.verMaj = 3;
    rec.verMin = 0;
    func_0209f840(rec.len, 0x2d, 2);
    rec.hsType = 1;
    rec.cverMaj = 3;
    rec.cverMin = 0;
    func_0209f840(rec.hsLen, 0x29, 3);
    func_0209f840(&rec.time, 0, 4);
    func_0209c228(func_0209c198());
    for (i = 0; i < 28; i++) {
        rec.rnd.b[i] = func_0209c244(0, 0xff);
    }
    __memcpy(&ssl->time, &rec.time, 4);
    __memcpy(&ssl->rnd, &rec.rnd, 28);
    rec.sidLen = 0;
    rec.csLen = 0x200;
    v = data_020fdfb4;
    rec.cs = (u8)(v >> 8) | ((v << 8) & 0xff00);
    rec.comp = 0;
    rec.compLen = 1;
    func_0209b2f8(ssl->md5, (u8 *)&rec + 5, 0x2d);
    func_0209da4c(ssl->sha1, (u8 *)&rec + 5, 0x2d);
    if (!func_0209ebc0(&c->send, (const char *)&rec, 0x32)) {
        return 2;
    }
    func_0209c578(8, 4, 0xf, data_0210f80c);
    return 1;
}

#pragma thumb reset
