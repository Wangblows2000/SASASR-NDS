#ifndef LIBS_GAMESPY_COMMON_GSCRYPT_H
#define LIBS_GAMESPY_COMMON_GSCRYPT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void gsiCryptGenerateRandomPadding(u8 *buf, u32 n);
void gsCryptRSAEncryptBuffer(s32 p0, s32 p1, s32 p2, s32 p3);
s32 gsiCryptRSAEncryptPkcs1(u8 *key, const u8 *msg, u32 len, u8 *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_GSCRYPT_H */
