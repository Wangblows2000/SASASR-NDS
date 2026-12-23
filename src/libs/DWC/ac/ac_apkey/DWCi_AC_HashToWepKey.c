#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x58];
} UnkHashCtx_02070adc;

void MATH_MD5Init(UnkHashCtx_02070adc *ctx);
void MATH_MD5Update(UnkHashCtx_02070adc *ctx, const void *data, u32 len);
void MATH_MD5GetHash(UnkHashCtx_02070adc *ctx, u8 *digest);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

void DWCi_AC_HashToWepKey(const void *data, void *out) {
    UnkHashCtx_02070adc ctx;
    u8 digest[0x14];
    MATH_MD5Init(&ctx);
    MATH_MD5Update(&ctx, data, 0x18);
    MATH_MD5GetHash(&ctx, digest);
    MI_CpuCopy8(digest + 3, out, 0xd);
}

#pragma thumb reset
