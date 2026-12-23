#include <nitro/types.h>

typedef struct {
    u8 pad[0x10c];
    void *ifp;
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0xa4];
    UnkStruct_SockCtx *ctx;
    u8 pad2[4];
    volatile s16 flags;
    s8 blockFlag;
} UnkStruct_Sock;

s32 SOCL_SocketIsInvalid(UnkStruct_Sock *s);
void *SOCLi_CreateCommandPacket(void *func, void *sock, s32 flag);
s32 SOCLi_ExecCommandPacketInSendPipe(void *ifp, void *msg);
s32 SOCLi_ShutdownCallBack(void *msg);

#pragma thumb on

static inline BOOL IsOpen(UnkStruct_Sock *s) {
    BOOL r = FALSE;
    if (s != NULL) { r = (s->flags & 1) ? TRUE : FALSE; }
    return r;
}

s32 SOCL_Shutdown(UnkStruct_Sock *s) {
    UnkStruct_SockCtx *ctx;
    void *msg;

    if (SOCL_SocketIsInvalid(s)) {
        return -28;
    }
    if (!IsOpen(s)) {
        return -39;
    }
    if (!(s->flags & 4) || (s->flags & 8)) {
        return -56;
    }
    s->flags |= 8;
    ctx = s->ctx;
    if (ctx != NULL && ctx->ifp != NULL) {
        s32 ret = 0;
        msg = SOCLi_CreateCommandPacket(SOCLi_ShutdownCallBack, ctx->ifp, s->blockFlag);
        if (msg == NULL) {
            return -33;
        }
        ret = SOCLi_ExecCommandPacketInSendPipe(ctx->ifp, msg);
        return ret;
    }
    return 0;
}

#pragma thumb reset
