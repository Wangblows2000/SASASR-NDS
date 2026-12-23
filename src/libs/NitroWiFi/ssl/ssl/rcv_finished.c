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

void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 memcmp(const void *a, const void *b, u32 n);
void finished_md5(UnkStruct_020bdab0 *ctx, u8 *out, u8 flag);
void finished_sha1(UnkStruct_020bdab0 *ctx, u8 *out, u8 flag);

#pragma thumb on
void rcv_finished(UnkStruct_020bdab0 *ctx, u8 *mac) {
    u8 buf[0x14];
    u8 side;
    MI_CpuCopy8(ctx->md5, ctx->md5Bak, 0x58);
    side = 1;
    finished_md5(ctx, buf, side);
    MI_CpuCopy8(ctx->md5Bak, ctx->md5, 0x58);
    if (memcmp(mac, buf, 0x10) != 0) {
        ctx->state = 9;
        return;
    }
    MI_CpuCopy8(ctx->sha, ctx->shaBak, 0x5c);
    finished_sha1(ctx, buf, side);
    MI_CpuCopy8(ctx->shaBak, ctx->sha, 0x5c);
    mac += 0x10;
    if (memcmp(mac, buf, 0x14) != 0) {
        ctx->state = 9;
        return;
    }
    ctx->state = 6;
}
#pragma thumb reset
