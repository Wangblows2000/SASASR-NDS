#ifndef LIBS_NITROSDK_CRYPTO_RC4_H
#define LIBS_NITROSDK_CRYPTO_RC4_H

#include <nitro/types.h>
#include "base.h"

typedef struct CRYPTORC4Context CRYPTORC4Context;

struct CRYPTORC4Context {
    /* 000 */ u8 i;  /* saved between calls of CRYPTO_RC4Encrypt */
    /* 001 */ u8 j;
    /* 002 */ u8 pad_2[2];
    /* 004 */ u8 s[256];
};

#ifdef __cplusplus
extern "C" {
#endif

void CRYPTO_RC4Init(CRYPTORC4Context *ctx, const u8 *key, u32 keyLen);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CRYPTO_RC4_H */
