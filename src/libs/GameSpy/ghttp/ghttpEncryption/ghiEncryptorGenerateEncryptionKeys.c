#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0209f960 {
    u8 pad0[0x320];
    u8 macA[20];        /* 0x320 */
    u8 macB[20];        /* 0x334 */
    u8 keyA[16];        /* 0x348 */
    u8 keyB[16];        /* 0x358 */
    u8 pad368[0x388 - 0x368];
    s32 macLenA;        /* 0x388 */
    s32 macLenB;        /* 0x38c */
    s32 keyLenA;        /* 0x390 */
    s32 keyLenB;        /* 0x394 */
    u8 pad398[8];
    u8 rc4A[0x102];     /* 0x3a0 */
    u8 rc4B[0x102];     /* 0x4a2 */
    u8 pad5A4[0x664 - 0x5a4];
    u8 rndA[32];        /* 0x664 */
    u8 rndB[32];        /* 0x684 */
    u8 pre[48];         /* 0x6a4 */
    u8 master[48];      /* 0x6d4 */
} UnkStruct_0209f960;

typedef struct { u8 b[0x68]; } ShaCtx;
typedef struct { u8 b[0x58]; } Md5Ctx;

extern const char data_0210f798[];
extern const char data_0210f79c[];
extern const char data_0210f7a0[];
extern const char data_0210f7a4[];
extern const char data_0210f7ac[];

/* The SHA-1 calls return a status: declared void, CW shares the constants differently. */
s32 GSSHA1Reset(ShaCtx *c);
s32 GSSHA1Input(ShaCtx *c, const void *p, u32 n);
s32 GSSHA1Result(ShaCtx *c, u8 *out);
void MD5Init(Md5Ctx *c);
void MD5Update(Md5Ctx *c, const void *p, u32 n);
void MD5Final(u8 *out, Md5Ctx *c);
void RC4Init(u8 *state, const u8 *key, s32 len);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

void *__memcpy(void *dst, const void *src, unsigned long n);

static inline void Derive(ShaCtx *sha, Md5Ctx *md5, u8 *dig, u8 *out, const char *label, u32 n, u8 *secret, u8 *r1, u8 *r2) {
    GSSHA1Reset(sha);
    GSSHA1Input(sha, label, n);
    GSSHA1Input(sha, secret, 48);
    GSSHA1Input(sha, r1, 32);
    GSSHA1Input(sha, r2, 32);
    GSSHA1Result(sha, dig);
    MD5Init(md5);
    MD5Update(md5, secret, 48);
    MD5Update(md5, dig, 20);
    MD5Final(out, md5);
}

void ghiEncryptorGenerateEncryptionKeys(UnkStruct_0209f960 *s) {
    ShaCtx sha;
    Md5Ctx md5;
    u8 dig[20];
    u8 k3[16];
    u8 k2[16];
    u8 k1[16];
    u8 k0[16];
    Derive(&sha, &md5, dig, s->master, data_0210f798, 1, s->pre, s->rndB, s->rndA);
    Derive(&sha, &md5, dig, s->master + 16, data_0210f79c, 2, s->pre, s->rndB, s->rndA);
    Derive(&sha, &md5, dig, s->master + 32, data_0210f7a0, 3, s->pre, s->rndB, s->rndA);
    Derive(&sha, &md5, dig, k0, data_0210f798, 1, s->master, s->rndA, s->rndB);
    Derive(&sha, &md5, dig, k1, data_0210f79c, 2, s->master, s->rndA, s->rndB);
    Derive(&sha, &md5, dig, k2, data_0210f7a0, 3, s->master, s->rndA, s->rndB);
    Derive(&sha, &md5, dig, k3, data_0210f7a4, 4, s->master, s->rndA, s->rndB);

    __memcpy(s->macA, k0, 16);
    __memcpy(s->macB, k1, 16);
    __memcpy(s->keyA, k2, 16);
    __memcpy(s->keyB, k3, 16);
    s->macLenA = 16;
    s->macLenB = 16;
    s->keyLenA = 16;
    s->keyLenB = 16;
    RC4Init(s->rc4A, s->keyA, s->keyLenA);
    RC4Init(s->rc4B, s->keyB, s->keyLenB);
    gsDebugFormat(8, 4, 15, data_0210f7ac);
}

#pragma thumb reset
