#ifndef W26_MD5_H
#define W26_MD5_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* MD5 context used by MD5Init_rakuraku/MD5Update_rakuraku/MD5Final_rakuraku (size 0x58) */
typedef struct {
    u32 state[4];   /* 0x00 */
    u32 bits[2];    /* 0x10 bit count, low/high */
    u8 block[64];   /* 0x18 */
} Md5Ctx;

void MD5Init_rakuraku(Md5Ctx *ctx);
void MD5Update_rakuraku(Md5Ctx *ctx, const u8 *in, u32 len);
void MD5Final_rakuraku(u8 *digest, Md5Ctx *ctx);
void MD5Transform_rakuraku(Md5Ctx *ctx, const u8 *block);
void Encode_rakuraku(u8 *out, const u32 *in, u32 len);
void Decode_rakuraku(u32 *out, const u8 *in, u32 len);
void MD5_memcpy_rakuraku(void *dst, const void *src, u32 n);
void MD5_memset_rakuraku(void *dst, int v, u32 n);

#ifdef __cplusplus
}
#endif
#endif
