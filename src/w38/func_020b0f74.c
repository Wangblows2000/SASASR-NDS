#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char data[0x578];
    s32 len;
} UnkStruct_020b0f74_buf;

typedef struct {
    u8 pad[0x44];
    char key[1];
} UnkStruct_020b0f74_ctx;

char *func_020e37a0(char *dst, const char *src);
s32 func_020e378c(const char *s);
void func_020b0e74(char *key, s32 keylen, char *data, s32 len);
void func_020b0dfc(const u8 *src, s32 len, u8 *dst);

void func_020b0f74(UnkStruct_020b0f74_ctx *ctx, UnkStruct_020b0f74_buf *b, const s8 *str, s32 len) {
    char tmp[0x44];
    if (len < 1 || len > 0x41 || str[(u32)(len - 1)] != 0) {
        return;
    }
    func_020e37a0(tmp, (const char *)str);
    func_020b0e74(ctx->key, func_020e378c(ctx->key), tmp, len - 1);
    func_020b0dfc((u8 *)tmp, len - 1, (u8 *)b->data + b->len);
    b->len += func_020e378c(b->data + b->len) + 1;
}

#pragma thumb reset
