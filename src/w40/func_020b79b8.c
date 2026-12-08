#include <nitro/types.h>

typedef struct {
    u8 pad[0xf8];
    s32 count;
    u16 limit;
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0xa0];
    UnkStruct_SockCtx *ctx;
} UnkStruct_Sock;

void *func_020b6fb4(void *func, void *sock, s32 flag);
s32 func_020b7088(void *sock, void *msg);
s32 func_020b79f4(void *msg);

#pragma thumb on

s32 func_020b79b8(UnkStruct_Sock *s) {
    void *msg;

    if (s->ctx->count < s->ctx->limit) {
        return 0;
    }
    s32 ret = 0;
    msg = func_020b6fb4(func_020b79f4, s, 0);
    if (msg == NULL) {
        return -33;
    }
    ret = func_020b7088(s, msg);
    return ret;
}

#pragma thumb reset
