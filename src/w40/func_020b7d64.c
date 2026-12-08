#include <nitro/types.h>

typedef struct {
    u8 pad[0x100];
    u16 port;
    u8 pad2[2];
    u8 queue[8];
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0xa4];
    UnkStruct_SockCtx *ctx;
} UnkStruct_Sock;

u32 func_020d83fc(void);
void func_020d8410(u32 e);
s32 func_020b7dd0(UnkStruct_Sock *s);
void func_020d6d2c(void *queue);

#pragma thumb on

s32 func_020b7d64(UnkStruct_Sock *s, s32 len, s32 min, u32 *outPort, s32 flags) {
    UnkStruct_SockCtx *ctx = s->ctx;
    s32 ret;
    u32 e;

    if (min > len) {
        min = len;
    }
    e = func_020d83fc();
    for (;;) {
        ret = func_020b7dd0(s);
        if (ret >= min) {
            if (ret >= len) {
                ret = len;
            }
            *outPort = ctx->port;
            break;
        }
        if (!(flags & 1)) {
            ret = 0;
            break;
        }
        func_020d6d2c(ctx->queue);
    }
    func_020d8410(e);
    return ret;
}

#pragma thumb reset
