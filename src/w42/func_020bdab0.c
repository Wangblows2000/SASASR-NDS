#include <nitro/types.h>

typedef struct {
    u8 secret[0x2ec];
    u8 sha[0x5c];
    u8 shaBak[0x5c];
    u8 md5[0x58];
    u8 md5Bak[0x58];
    u8 side;
    u8 state;
} UnkStruct_020bdab0;

void func_020d5208(const void *src, void *dst, u32 n);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_020bd98c(UnkStruct_020bdab0 *ctx, u8 *out, u8 flag);
void func_020bda1c(UnkStruct_020bdab0 *ctx, u8 *out, u8 flag);

#pragma thumb on
void func_020bdab0(UnkStruct_020bdab0 *ctx, u8 *mac) {
    u8 buf[0x14];
    u8 side;
    func_020d5208(ctx->md5, ctx->md5Bak, 0x58);
    side = 1;
    func_020bd98c(ctx, buf, side);
    func_020d5208(ctx->md5Bak, ctx->md5, 0x58);
    if (func_020e1324(mac, buf, 0x10) != 0) {
        ctx->state = 9;
        return;
    }
    func_020d5208(ctx->sha, ctx->shaBak, 0x5c);
    func_020bda1c(ctx, buf, side);
    func_020d5208(ctx->shaBak, ctx->sha, 0x5c);
    mac += 0x10;
    if (func_020e1324(mac, buf, 0x14) != 0) {
        ctx->state = 9;
        return;
    }
    ctx->state = 6;
}
#pragma thumb reset
