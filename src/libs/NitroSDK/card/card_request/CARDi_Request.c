#include <nitro/types.h>

typedef struct {
    s32 state;
} UnkCmd_020c9958;

typedef struct {
    UnkCmd_020c9958 *cmd;
    volatile u32 flags;
    u8 pad8[0x514];
    u32 tick;
} UnkSndCtx_020c9958;

typedef struct {
    u32 f0;
    u32 tick;
} UnkSndShared_020c9958;

extern UnkSndShared_020c9958 OSi_ThreadInfo;

BOOL PXI_IsCallbackReady(s32 tag, BOOL flag);
void OS_SpinWaitSysCycles(u32 usec);
s32 PXI_SendWordByFifo(s32 tag, u32 data, BOOL flag);
void DC_FlushRange(void *p, u32 size);
void DC_WaitWriteBufferEmpty(void);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_SleepThread(void *queue);
void DC_InvalidateRange(void *p, u32 size);

#pragma thumb on
static inline void SendFifo_020c9958(u32 data)
{
    while (PXI_SendWordByFifo(0xb, data, TRUE) < 0) {
    }
}

BOOL CARDi_Request(UnkSndCtx_020c9958 *ctx, u32 data, s32 retry)
{
    s32 state;

    if (!(ctx->flags & 2)) {
        ctx->flags |= 2;
        while (!PXI_IsCallbackReady(0xb, TRUE)) {
            OS_SpinWaitSysCycles(0x32);
        }
        CARDi_Request(ctx, 0, 1);
    }
    DC_FlushRange(ctx->cmd, 0x60);
    DC_WaitWriteBufferEmpty();
    ctx->tick = OSi_ThreadInfo.tick;
    do {
        u32 old;
        ctx->flags |= 0x20;
        SendFifo_020c9958(data);
        if (data == 0) {
            SendFifo_020c9958((u32)ctx->cmd);
        }
        old = OS_DisableInterrupts();
        while (ctx->flags & 0x20) {
            OS_SleepThread(NULL);
        }
        OS_RestoreInterrupts(old);
        DC_InvalidateRange(ctx->cmd, 0x60);
        state = ctx->cmd->state;
        if (state != 4) {
            break;
        }
    } while (--retry > 0);
    return state == 0;
}
#pragma thumb reset
