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

char *strcpy(char *dst, const char *src);
s32 strlen(const char *s);
void gs_encrypt(char *key, s32 keylen, char *data, s32 len);
void gs_encode(const u8 *src, s32 len, u8 *dst);

void compute_challenge_response(UnkStruct_020b0f74_ctx *ctx, UnkStruct_020b0f74_buf *b, const s8 *str, s32 len) {
    char tmp[0x44];
    if (len < 1 || len > 0x41 || str[(u32)(len - 1)] != 0) {
        return;
    }
    strcpy(tmp, (const char *)str);
    gs_encrypt(ctx->key, strlen(ctx->key), tmp, len - 1);
    gs_encode((u8 *)tmp, len - 1, (u8 *)b->data + b->len);
    b->len += strlen(b->data + b->len) + 1;
}

#pragma thumb reset
