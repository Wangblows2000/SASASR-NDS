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

extern UnkSndShared_020c9958 data_02129724;

BOOL func_020d88b8(s32 tag, BOOL flag);
void func_020d8478(u32 usec);
s32 func_020d88dc(s32 tag, u32 data, BOOL flag);
void func_020d752c(void *p, u32 size);
void func_020d7550(void);
u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d2c(void *queue);
void func_020d74f4(void *p, u32 size);

#pragma thumb on
static inline void SendFifo_020c9958(u32 data)
{
    while (func_020d88dc(0xb, data, TRUE) < 0) {
    }
}

BOOL func_020c9958(UnkSndCtx_020c9958 *ctx, u32 data, s32 retry)
{
    s32 state;

    if (!(ctx->flags & 2)) {
        ctx->flags |= 2;
        while (!func_020d88b8(0xb, TRUE)) {
            func_020d8478(0x32);
        }
        func_020c9958(ctx, 0, 1);
    }
    func_020d752c(ctx->cmd, 0x60);
    func_020d7550();
    ctx->tick = data_02129724.tick;
    do {
        u32 old;
        ctx->flags |= 0x20;
        SendFifo_020c9958(data);
        if (data == 0) {
            SendFifo_020c9958((u32)ctx->cmd);
        }
        old = func_020d83fc();
        while (ctx->flags & 0x20) {
            func_020d6d2c(NULL);
        }
        func_020d8410(old);
        func_020d74f4(ctx->cmd, 0x60);
        state = ctx->cmd->state;
        if (state != 4) {
            break;
        }
    } while (--retry > 0);
    return state == 0;
}
#pragma thumb reset
