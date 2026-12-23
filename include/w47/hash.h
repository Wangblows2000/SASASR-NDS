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

void MATHi_MD5ProcessBlock(W47_Md5Ctx *ctx);
void MATH_MD5Update(W47_Md5Ctx *ctx, const void *data, u32 len);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void MI_CpuFill8(void *dst, s32 c, u32 n);

#ifdef __cplusplus
}
#endif
#endif
