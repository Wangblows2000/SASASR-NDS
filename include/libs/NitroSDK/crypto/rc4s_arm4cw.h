#ifndef LIBS_NITROSDK_CRYPTO_RC4S_ARM4CW_H
#define LIBS_NITROSDK_CRYPTO_RC4S_ARM4CW_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void CRYPTO_RC4Encrypt(void *ctx, const u8 *src, s32 len, u8 *dst);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CRYPTO_RC4S_ARM4CW_H */
