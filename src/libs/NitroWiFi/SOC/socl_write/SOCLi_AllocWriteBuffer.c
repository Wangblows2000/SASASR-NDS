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

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
s32 SOCLi_GetWriteBufferFreeSize(UnkStruct_Sock *s);
void OS_SleepThread(void *queue);

#pragma thumb on

s32 SOCLi_AllocWriteBuffer(UnkStruct_Sock *s, s32 len, s32 min, u32 *outPort, s32 flags) {
    UnkStruct_SockCtx *ctx = s->ctx;
    s32 ret;
    u32 e;

    if (min > len) {
        min = len;
    }
    e = OS_DisableInterrupts();
    for (;;) {
        ret = SOCLi_GetWriteBufferFreeSize(s);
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
        OS_SleepThread(ctx->queue);
    }
    OS_RestoreInterrupts(e);
    return ret;
}

#pragma thumb reset
