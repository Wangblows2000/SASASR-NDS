#ifndef W33_MD5_H
#define W33_MD5_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W33Md5 {
    u32 state[4];       /* 0x00 */
    u32 count[2];       /* 0x10 */
    u8 buffer[64];      /* 0x18 */
} W33Md5;

void MD5Update(W33Md5 *ctx, const u8 *in, u32 len);
void MD5Transform(W33Md5 *ctx, const u8 *block);
void Encode_md5c(u8 *out, const u32 *in, u32 len);
void Decode_md5c(u32 *out, const u8 *in, u32 len);
void MD5_memcpy(void *dst, const void *src, u32 n);
void MD5_memset(void *dst, s32 v, u32 n);

#ifdef __cplusplus
}
#endif
#endif
