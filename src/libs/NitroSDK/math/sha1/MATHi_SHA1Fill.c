#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 h[5];
    u8 block[64];
    u32 count;
    u32 blocksLo;
    u32 blocksHi;
} UnkStruct_020d06f4;

extern void (*sProcessBlockFunc_sha1)(UnkStruct_020d06f4 *ctx);
void MI_CpuFill8(void *dst, s32 c, u32 n);

void MATHi_SHA1Fill(UnkStruct_020d06f4 *ctx, s32 c, u32 n) {
    while (n != 0) {
        u32 k = 64 - ctx->count;
        if (k > n) {
            k = n;
        }
        MI_CpuFill8(ctx->block + ctx->count, c, k);
        n -= k;
        ctx->count += k;
        if (ctx->count >= 64) {
            sProcessBlockFunc_sha1(ctx);
            ctx->count = 0;
            if (++ctx->blocksLo == 0) {
                ++ctx->blocksHi;
            }
        }
    }
}

#pragma thumb reset
