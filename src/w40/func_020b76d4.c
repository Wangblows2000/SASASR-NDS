#include <nitro/types.h>

typedef struct {
    u8 pad[0xfe];
    s8 noBlock;
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0xa0];
    UnkStruct_SockCtx *ctx;
    u8 pad2[0xb];
    s8 type;
} UnkStruct_Sock;

s32 func_020b7a2c(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4, s32 a5);
s32 func_020b7750(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4, s32 a5);
void func_020b79b8(UnkStruct_Sock *s);

#pragma thumb on

s32 func_020b76d4(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4, s32 a5, s32 flags) {
    UnkStruct_SockCtx *ctx = s->ctx;
    BOOL use = ((flags & 2) && ctx != NULL) ? TRUE : FALSE;
    s8 saved;
    s32 ret;

    if (use) {
        saved = ctx->noBlock;
        ctx->noBlock = 1;
    }
    if (s->type == 1) {
        ret = func_020b7a2c(s, buf, len, a3, a4, a5);
    } else {
        ret = func_020b7750(s, buf, len, a3, a4, a5);
        if (ret >= 0) {
            func_020b79b8(s);
        }
    }
    if (use) {
        ctx->noBlock = saved;
    }
    return ret;
}

#pragma thumb reset
