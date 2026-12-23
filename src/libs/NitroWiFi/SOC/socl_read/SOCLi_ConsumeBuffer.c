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

void *SOCLi_CreateCommandPacket(void *func, void *sock, s32 flag);
s32 SOCLi_ExecCommandPacketInRecvPipe(void *sock, void *msg);
s32 SOCLi_ConsumeCallBack(void *msg);

#pragma thumb on

s32 SOCLi_ConsumeBuffer(UnkStruct_Sock *s) {
    void *msg;

    if (s->ctx->count < s->ctx->limit) {
        return 0;
    }
    s32 ret = 0;
    msg = SOCLi_CreateCommandPacket(SOCLi_ConsumeCallBack, s, 0);
    if (msg == NULL) {
        return -33;
    }
    ret = SOCLi_ExecCommandPacketInRecvPipe(s, msg);
    return ret;
}

#pragma thumb reset
