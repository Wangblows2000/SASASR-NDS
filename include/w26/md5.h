#ifndef W26_MD5_H
#define W26_MD5_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* MD5 context used by func_0207b52c/func_0207b554/func_0207b5cc (size 0x58) */
typedef struct {
    u32 state[4];   /* 0x00 */
    u32 bits[2];    /* 0x10 bit count, low/high */
    u8 block[64];   /* 0x18 */
} Md5Ctx;

void func_0207b52c(Md5Ctx *ctx);
void func_0207b554(Md5Ctx *ctx, const u8 *in, u32 len);
void func_0207b5cc(u8 *digest, Md5Ctx *ctx);
void func_0207b620(Md5Ctx *ctx, const u8 *block);
void func_0207be68(u8 *out, const u32 *in, u32 len);
void func_0207be94(u32 *out, const u8 *in, u32 len);
void func_0207bec0(void *dst, const void *src, u32 n);
void func_0207bed8(void *dst, int v, u32 n);

#ifdef __cplusplus
}
#endif
#endif
