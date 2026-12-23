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

extern UnkSndWork_020c9a2c cardi_common;
extern u8 sBackupCachePage_card_backup[];

void OSi_ReferSymbol(void *p);
u32 CARD_GetBackupSectorSize(void);
BOOL CARDi_Request(UnkSndCtx_020c9a2c *ctx, s32 command, s32 retry);
void DC_InvalidateRange(void *p, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void DC_FlushRange(void *p, u32 size);
void DC_WaitWriteBufferEmpty(void);

#pragma thumb on
void CARDi_RequestStreamCommandCore(UnkSndCtx_020c9a2c *ctx)
{
    s32 command = ctx->command;
    u32 mode = ctx->mode;
    s32 retry = ctx->retry;
    u32 chunk = 0x100;
    u32 size;

    OSi_ReferSymbol((void *)0x02000c6c);
    if (command == 0xb) {
        chunk = CARD_GetBackupSectorSize();
    } else if (command == 0xf) {
        chunk = cardi_common.cmd->f20;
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
            DC_InvalidateRange(sBackupCachePage_card_backup, size);
            ctx->cmd->src = ctx->src;
            ctx->cmd->dst = (u32)sBackupCachePage_card_backup;
            break;
        case 1:
        case 2:
            MI_CpuCopy8((void *)ctx->src, sBackupCachePage_card_backup, size);
            DC_FlushRange(sBackupCachePage_card_backup, size);
            DC_WaitWriteBufferEmpty();
            ctx->cmd->src = (u32)sBackupCachePage_card_backup;
            ctx->cmd->dst = ctx->dst;
            break;
        case 3:
            ctx->cmd->src = ctx->src;
            ctx->cmd->dst = ctx->dst;
            break;
        }
        if (!CARDi_Request(ctx, command, retry)) {
            return;
        }
        if (mode == 2) {
            if (!CARDi_Request(ctx, 9, 1)) {
                break;
            }
        } else if (mode == 0) {
            MI_CpuCopy8(sBackupCachePage_card_backup, (void *)ctx->dst, size);
        }
        ctx->src += size;
        ctx->dst += size;
        ctx->remain -= size;
    } while (ctx->remain != 0);
}
#pragma thumb reset
