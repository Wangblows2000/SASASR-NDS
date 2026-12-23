#ifndef LIBS_GAMESPY_COMMON_MD5C_H
#define LIBS_GAMESPY_COMMON_MD5C_H

#include <nitro/types.h>
#include "base.h"

typedef struct MD5_CTX MD5_CTX;


#ifdef __cplusplus
extern "C" {
#endif

extern s8 sHexDigits_md5c[];
extern u8 PADDING_md5c[];

void MD5Init(u8 *p0);
void MD5Update(MD5_CTX *ctx, const u8 *in, u32 len);
void MD5Final(u8 *digest, MD5_CTX *ctx);
void MD5Transform(MD5_CTX *ctx, const u8 *block);
void Encode_md5c(u8 *out, u32 *in, u32 len);
void Decode_md5c(u32 *out, const u8 *in, u32 len);
void MD5_memcpy(void);
void MD5_memset(void);
void MD5Print(u8 *in, char *out);
void MD5Digest(const u8 *data, u32 len, char *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_MD5C_H */
