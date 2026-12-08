#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x58];
} UnkHashCtx_02070adc;

void func_020d05a4(UnkHashCtx_02070adc *ctx);
void func_020d05cc(UnkHashCtx_02070adc *ctx, const void *data, u32 len);
void func_020d0660(UnkHashCtx_02070adc *ctx, u8 *digest);
void func_020d5208(const void *src, void *dst, u32 n);

void func_02070adc(const void *data, void *out) {
    UnkHashCtx_02070adc ctx;
    u8 digest[0x14];
    func_020d05a4(&ctx);
    func_020d05cc(&ctx, data, 0x18);
    func_020d0660(&ctx, digest);
    func_020d5208(digest + 3, out, 0xd);
}

#pragma thumb reset
