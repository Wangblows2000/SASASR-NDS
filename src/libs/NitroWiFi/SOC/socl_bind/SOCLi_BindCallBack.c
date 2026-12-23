#include <nitro/types.h>

typedef struct {
    u8 pad[0xe0];
    u8 mutex[0x18];
    s32 f8;
} UnkStruct_SockCtx;

typedef struct {
    u8 pad[0xa0];
    UnkStruct_SockCtx *ctx;
    u8 pad2[8];
    s16 flags;
} UnkStruct_Sock;

typedef struct {
    void *func;
    UnkStruct_Sock *sock;
    u8 pad[4];
    s8 type;
    u8 pad2[3];
    u16 port;
    u16 port2;
    u32 addr;
} UnkStruct_020b7584;

void OS_LockMutex(void *mutex);
void OS_UnlockMutex(void *mutex);
void CPS_SocBind(u16 a, u16 b, u32 c);
s32 CPS_TcpConnect(void);

#pragma thumb on

s32 SOCLi_BindCallBack(UnkStruct_020b7584 *msg) {
    UnkStruct_Sock *s = msg->sock;
    s32 err = 0;
    UnkStruct_SockCtx *ctx = s->ctx;

    OS_LockMutex(ctx->mutex);
    CPS_SocBind(msg->port, msg->port2, msg->addr);
    ctx->f8 = 0;
    if (msg->type == 0 || msg->type == 4) {
        err = CPS_TcpConnect();
    }
    OS_UnlockMutex(ctx->mutex);
    if (err != 0) {
        s->flags |= 0x40;
        return -76;
    }
    s->flags |= 4;
    return 0;
}

#pragma thumb reset
