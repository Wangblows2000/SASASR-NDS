#include <nitro/types.h>

typedef struct {
    s32 state;
    u8 pad4[8];
    u32 src;
    u32 dst;
    u32 size;
    u8 pad18[8];
    u32 f20;
} UnkCmd_020c9a2c;

typedef struct {
    UnkCmd_020c9a2c *cmd;
    volatile u32 flags;
    u8 pad8[0x4f4];
    u32 src;
    u32 dst;
    u32 remain;
    u8 pad508[8];
    s32 command;
    s32 retry;
    u32 mode;
} UnkSndCtx_020c9a2c;

typedef struct {
    UnkCmd_020c9a2c *cmd;
} UnkSndWork_020c9a2c;

extern UnkSndWork_020c9a2c data_02128940;
extern u8 data_02128e80[];

void func_02000b64(void *p);
u32 func_020c9ed4(void);
BOOL func_020c9958(UnkSndCtx_020c9a2c *ctx, s32 command, s32 retry);
void func_020d74f4(void *p, u32 size);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020d752c(void *p, u32 size);
void func_020d7550(void);

#pragma thumb on
void func_020c9a2c(UnkSndCtx_020c9a2c *ctx)
{
    s32 command = ctx->command;
    u32 mode = ctx->mode;
    s32 retry = ctx->retry;
    u32 chunk = 0x100;
    u32 size;

    func_02000b64((void *)0x02000c6c);
    if (command == 0xb) {
        chunk = func_020c9ed4();
    } else if (command == 0xf) {
        chunk = data_02128940.cmd->f20;
    }
    do {
        size = ctx->remain;
        if (chunk < size) {
            size = chunk;
        }
        ctx->cmd->size = size;
        if (ctx->flags & 0x40) {
            ctx->flags &= ~0x40;
            ctx->cmd->state = 7;
            return;
        }
        switch (mode) {
        case 0:
            func_020d74f4(data_02128e80, size);
            ctx->cmd->src = ctx->src;
            ctx->cmd->dst = (u32)data_02128e80;
            break;
        case 1:
        case 2:
            func_020d5208((void *)ctx->src, data_02128e80, size);
            func_020d752c(data_02128e80, size);
            func_020d7550();
            ctx->cmd->src = (u32)data_02128e80;
            ctx->cmd->dst = ctx->dst;
            break;
        case 3:
            ctx->cmd->src = ctx->src;
            ctx->cmd->dst = ctx->dst;
            break;
        }
        if (!func_020c9958(ctx, command, retry)) {
            return;
        }
        if (mode == 2) {
            if (!func_020c9958(ctx, 9, 1)) {
                break;
            }
        } else if (mode == 0) {
            func_020d5208(data_02128e80, (void *)ctx->dst, size);
        }
        ctx->src += size;
        ctx->dst += size;
        ctx->remain -= size;
    } while (ctx->remain != 0);
}
#pragma thumb reset
