#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 h[5];
    u8 block[64];
    u32 count;
    u32 blocksLo;
    u32 blocksHi;
} UnkStruct_020d06f4;

extern void (*data_02113c48)(UnkStruct_020d06f4 *ctx);
void func_020d5174(void *dst, s32 c, u32 n);

void func_020d06f4(UnkStruct_020d06f4 *ctx, s32 c, u32 n) {
    while (n != 0) {
        u32 k = 64 - ctx->count;
        if (k > n) {
            k = n;
        }
        func_020d5174(ctx->block + ctx->count, c, k);
        n -= k;
        ctx->count += k;
        if (ctx->count >= 64) {
            data_02113c48(ctx);
            ctx->count = 0;
            if (++ctx->blocksLo == 0) {
                ++ctx->blocksHi;
            }
        }
    }
}

#pragma thumb reset
