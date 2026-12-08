#ifndef W47_HASH_H
#define W47_HASH_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 h[4];
    u64 length;
    u8 block[64];
} W47_Md5Ctx;

void func_020d026c(W47_Md5Ctx *ctx);
void func_020d05cc(W47_Md5Ctx *ctx, const void *data, u32 len);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020d5174(void *dst, s32 c, u32 n);

#ifdef __cplusplus
}
#endif
#endif
