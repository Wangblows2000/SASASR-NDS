#ifndef W96_SSL_H
#define W96_SSL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct { u8 b[0x68]; } W96ShaCtx;
typedef struct { u8 b[0x58]; } W96Md5Ctx;

/* SSL session state (record layer keys, RC4 states) */
typedef struct W96Ssl {
    u8 pad0[0x310];
    u8 seqA[8];         /* 0x310 */
    u8 seqB[8];         /* 0x318 */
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
} W96Ssl;

void func_0209d9ac(W96ShaCtx *c);
void func_0209da4c(W96ShaCtx *c, const void *p, u32 n);
void func_0209d9ec(W96ShaCtx *c, u8 *out);
void func_0209b2d0(W96Md5Ctx *c);
void func_0209b2f8(W96Md5Ctx *c, const void *p, u32 n);
void func_0209b370(u8 *out, W96Md5Ctx *c);
void func_0209d8e8(u8 *state, const u8 *key, s32 len);
void func_0209d950(u8 *state, const u8 *src, u8 *dst, s32 len);
void func_0209f840(u8 *dst, u32 val, s32 n);
void func_020e1294(void *dst, const void *src, u32 n);
void func_020e12e0(void *dst, s32 val, u32 size);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);

#ifdef __cplusplus
}
#endif
#endif
