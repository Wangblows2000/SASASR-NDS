#ifndef W47_SHA1_H
#define W47_SHA1_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 h[5];
    u8 block[64];
    u32 count;
    u32 blocksLo;
    u32 blocksHi;
} W47_Sha1Ctx;

void func_020d0794(W47_Sha1Ctx *ctx);
void func_020d07c8(W47_Sha1Ctx *ctx, const void *data, u32 len);
void func_020d084c(W47_Sha1Ctx *ctx, void *digest);

#ifdef __cplusplus
}
#endif
#endif
