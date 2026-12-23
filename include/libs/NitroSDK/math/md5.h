#ifndef LIBS_NITROSDK_MATH_MD5_H
#define LIBS_NITROSDK_MATH_MD5_H

#include <nitro/types.h>
#include "base.h"

typedef struct MATHMD5Context MATHMD5Context;

struct MATHMD5Context {
    /* 000 */ u32 state[4];  /* a, b, c, d */
    /* 010 */ u64 length;  /* bytes so far */
    /* 018 */ u8 buffer[64];  /* also read as u32[16] */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sPadding_md5[];
extern const u32 sMessageIndex_md5[48];
extern const u32 sSineTable_md5[64];

void MATHi_MD5ProcessBlock(MATHMD5Context *ctx);
void MATH_MD5Init(u8 *p0);
void MATH_MD5Update(MATHMD5Context *ctx, const void *data, u32 len);
void MATH_MD5GetHash(MATHMD5Context *ctx, void *digest);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MATH_MD5_H */
