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

void func_0209b2f8(W33Md5 *ctx, const u8 *in, u32 len);
void func_0209b3c4(W33Md5 *ctx, const u8 *block);
void func_0209bc0c(u8 *out, const u32 *in, u32 len);
void func_0209bc3c(u32 *out, const u8 *in, u32 len);
void func_0209bc74(void *dst, const void *src, u32 n);
void func_0209bc7c(void *dst, s32 v, u32 n);

#ifdef __cplusplus
}
#endif
#endif
