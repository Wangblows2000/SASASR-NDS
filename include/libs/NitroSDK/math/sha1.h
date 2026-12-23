#ifndef LIBS_NITROSDK_MATH_SHA1_H
#define LIBS_NITROSDK_MATH_SHA1_H

#include <nitro/types.h>
#include "base.h"

typedef struct MATHSHA1Context MATHSHA1Context;
typedef struct MATHiHMACParam MATHiHMACParam;
typedef struct UnkStruct_020d09cc UnkStruct_020d09cc;

struct MATHSHA1Context {
    /* 000 */ u32 h[5];
    /* 014 */ u8 block[64];  /* words 6 (+2c) and 14 (+4c) are masked in overlay table mode */
    /* 054 */ u32 blockIndex;  /* bytes in block */
    /* 058 */ u32 blocksLow;  /* full blocks */
    /* 05c */ u32 blocksHigh;
};

struct MATHiHMACParam {
    /* 000 */ u32 digestLength;  /* 14 for SHA-1 */
    /* 004 */ u32 blockLength;  /* 40 */
    /* 008 */ void *context;
    /* 00c */ u8 *digestWork;  /* inner digest */
    /* 010 */ void (*init)(void *context);
    /* 014 */ void (*update)(void *context, const void *data, u32 length);
    /* 018 */ void (*getHash)(void *context, void *digest);
};

struct UnkStruct_020d09cc {
    u32 digestLen;
    u32 blockLen;
    void *ctx;
    void *work;
    void (*init)(MATHSHA1Context *);
    void (*update)(MATHSHA1Context *, const void *, u32);
    void (*final)(MATHSHA1Context *, void *);
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sPadding_sha1[];
extern u8 data_02102831[];
extern const UnkStruct_020d09cc sHmacParam_sha1;
extern void (*sProcessBlockFunc_sha1)(MATHSHA1Context *);
extern u8 sOverlayTableMode_sha1[];

void MATHi_SHA1ProcessBlockForOverlay(MATHSHA1Context *o);
void MATHi_SHA1Fill(MATHSHA1Context *ctx, s32 c, u32 n);
s32 MATHi_SetOverlayTableMode(s32 p0);
void MATH_SHA1Init(u8 *p0);
void MATH_SHA1Update(MATHSHA1Context *ctx, const void *data, u32 len);
void MATH_SHA1GetHash(MATHSHA1Context *c, void *digest);
void MATH_CalcSHA1(void *digest, const void *data, u32 len);
void MATH_CalcHMACSHA1(void *digest, const void *data, u32 len, const void *key, u32 keyLen);
void MATHi_CalcHMAC(u8 *out, const u8 *data, u32 dataLen, const u8 *key, u32 keyLen, MATHiHMACParam *h);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MATH_SHA1_H */
