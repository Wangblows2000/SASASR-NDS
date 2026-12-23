#include <nitro/types.h>
#include "libs/NitroSDK/card/card_backup.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/card/card_request.h"
#include "libs/NitroSDK/card/card_task.h"
#include "libs/NitroSDK/init/crt0.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkCard_020c9b84 UnkCard_020c9b84;
typedef struct UnkReq_02128e40 UnkReq_02128e40;
typedef struct UnkSndWork_020c9a2c UnkSndWork_020c9a2c;

struct UnkCard_020c9b84 {
    CARDiCommandArg *cmd;
};

struct UnkReq_02128e40 {
    u32 src;
    u32 dst;
    u32 pad8[2];
    u32 len;
    u32 cb;
    u32 arg;
};

struct UnkSndWork_020c9a2c {
    CARDiCommandArg *cmd;
};

#pragma thumb on
void CARDi_RequestStreamCommandCore(CARDiCommon *ctx)
{
    s32 command = ctx->req_type;
    u32 mode = ctx->req_mode;
    s32 retry = ctx->req_retry;
    u32 chunk = 0x100;
    u32 size;

    ((void (*)(void *))OSi_ReferSymbol)((void *)0x02000c6c);
    if (command == 0xb) {
        chunk = CARD_GetBackupSectorSize();
    } else if (command == 0xf) {
        chunk = (*(UnkSndWork_020c9a2c *)cardi_common).cmd->spec.subsect_size;
    }
    do {
        size = ctx->len;
        if (chunk < size) {
            size = chunk;
        }
        ctx->cmd->len = size;
        if (ctx->flag & 0x40) {
            ctx->flag &= ~0x40;
            ctx->cmd->result = 7;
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
        if (!((BOOL (*)(CARDiCommon *, s32, s32))CARDi_Request)(ctx, command, retry)) {
            return;
        }
        if (mode == 2) {
            if (!((BOOL (*)(CARDiCommon *, s32, s32))CARDi_Request)(ctx, 9, 1)) {
                break;
            }
        } else if (mode == 0) {
            MI_CpuCopy8(sBackupCachePage_card_backup, (void *)ctx->dst, size);
        }
        ctx->src += size;
        ctx->dst += size;
        ctx->len -= size;
    } while (ctx->len != 0);
}

void CARDi_IdentifyBackupCore(s32 type) {
    CARDiCommandArg *c = (*(UnkCard_020c9b84 *)cardi_common).cmd;
    u32 size;
    u32 kind;
    u32 vendor;

    MI_CpuFill8(&c->spec.total_size, 0, 0x48);
    c->type = type;
    c->spec.caps = 0x203f;
    if (type == 0) {
        return;
    }
    size = 1 << (u8)(type >> 8);
    kind = (u8)type;
    vendor = (u8)(type >> 16);
    c->spec.total_size = size;
    c->spec.initial_status = 0xff;
    if (kind == 1) {
        switch (size) {
        case 0x200:
            c->spec.page_size = 0x10;
            c->spec.addr_width = 1;
            c->spec.program_page = 5;
            c->spec.initial_status = 0xf0;
            break;
        case 0x2000:
            c->spec.page_size = 0x20;
            c->spec.addr_width = 2;
            c->spec.program_page = 5;
            c->spec.initial_status = 0;
            break;
        case 0x10000:
            c->spec.page_size = 0x80;
            c->spec.addr_width = 2;
            c->spec.program_page = 0xa;
            c->spec.initial_status = 0;
            break;
        case 0x20000:
            c->spec.page_size = 0x100;
            c->spec.addr_width = 3;
            c->spec.program_page = 5;
            c->spec.initial_status = 0;
            break;
        default:
            goto fail;
        }
        c->spec.sect_size = c->spec.page_size;
        c->spec.caps |= 0x40;
        c->spec.caps |= 0x100;
        c->spec.caps |= 0x200;
        c->spec.caps |= 0x4000;
        return;
    } else if (kind == 2) {
        switch (size) {
        case 0x40000:
        case 0x80000:
        case 0x100000:
            c->spec.write_page = 0x19;
            c->spec.write_page_total = 300;
            c->spec.erase_page = 300;
            c->spec.erase_sector = 5000;
            c->spec.caps |= 0x80;
            c->spec.caps |= 0x400;
            break;
        case 0x200000:
            c->spec.write_page = 0x17;
            c->spec.write_page_total = 300;
            c->spec.erase_sector = 500;
            c->spec.erase_sector_total = 5000;
            c->spec.erase_chip = 10000;
            c->spec.erase_chip_total = 60000;
            c->spec.initial_status = 0;
            c->spec.caps |= 0x80;
            c->spec.caps |= 0x400;
            c->spec.caps |= 0x1000;
            c->spec.caps |= 0x4000;
            break;
        case 0x400000:
            c->spec.erase_sector = 600;
            c->spec.erase_sector_total = 3000;
            c->spec.erase_subsector = 70;
            c->spec.erase_subsector_total = 150;
            c->spec.erase_chip = 23000;
            c->spec.erase_chip_total = 800000;
            c->spec.initial_status = 0;
            c->spec.subsect_size = 0x1000;
            c->spec.caps |= 0x8000;
            c->spec.caps |= 0x1000;
            c->spec.caps |= 0x4000;
            break;
        case 0x800000:
            if (vendor == 0) {
                c->spec.erase_sector = 1000;
                c->spec.erase_sector_total = 3000;
                c->spec.erase_chip = 68000;
                c->spec.erase_chip_total = 160000;
                c->spec.initial_status = 0;
                c->spec.caps |= 0x1000;
                c->spec.caps |= 0x4000;
            } else if (vendor == 1) {
                c->spec.erase_sector = 1000;
                c->spec.erase_sector_total = 3000;
                c->spec.erase_chip = 68000;
                c->spec.erase_chip_total = 160000;
                c->spec.initial_status = 0x84;
                c->spec.caps |= 0x1000;
                c->spec.caps |= 0x4000;
            }
            break;
        default:
            goto fail;
        }
        c->spec.sect_size = 0x10000;
        c->spec.page_size = 0x100;
        c->spec.addr_width = 3;
        c->spec.program_page = 5;
        c->spec.caps |= 0x40;
        c->spec.caps |= 0x100;
        c->spec.caps |= 0x200;
        c->spec.caps |= 0x800;
        return;
    } else if (kind == 3) {
        if (size == 0x2000 || size == 0x8000) {
            c->spec.page_size = size;
            c->spec.sect_size = size;
            c->spec.addr_width = 2;
            c->spec.initial_status = 0;
            c->spec.caps |= 0x40;
            c->spec.caps |= 0x100;
            c->spec.caps |= 0x200;
            c->spec.caps |= 0x4000;
            return;
        }
    }
fail:
    c->type = 0;
    c->spec.total_size = 0;
    (*(UnkCard_020c9b84 *)cardi_common).cmd->result = 3;
}

void CARDi_IdentifyBackupTask(u8 *p0) {
    CARDi_Request((CARDiCommon *)p0, 2, 1);
    *(u32 *)((u8 *)*(u32 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x10) = (u32)sBackupCachePage_card_backup;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x14) = 1;
    CARDi_Request((CARDiCommon *)p0, 6, 1);
}

void CARDi_BeginBackupCommand(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())OSi_ReferSymbol)(0x2000c6c);
    CARD_CheckEnabled();
    s32 t0 = CARDi_GetAccessLevel();
    if ((s32)p0 != (t0 & (s32)p0)) {
        ((s32 (*)())OS_Terminate)((t0 & (s32)p0));
    }
    CARDi_WaitTask((UnkCard_02128940 *)cardi_common, 1, p1, (void *)p2);
}

BOOL CARDi_RequestStreamCommand(u32 page, u32 src, u32 dst, u32 cb, u32 arg, BOOL async, u32 len, u32 x, u32 y) {
    CARDi_BeginBackupCommand(y == 0 ? 1 : 2, cb, arg);
    *(u32 *)(data_02128dc0 + 0x7c) = page;
    (*(UnkReq_02128e40 *)data_02128e40).src = src;
    (*(UnkReq_02128e40 *)data_02128e40).dst = dst;
    (*(UnkReq_02128e40 *)data_02128e40).len = len;
    (*(UnkReq_02128e40 *)data_02128e40).cb = x;
    (*(UnkReq_02128e40 *)data_02128e40).arg = y;
    return ((BOOL (*)(void (*)(void *), BOOL))CARDi_ExecuteTask)(((void (*)(void *))CARDi_RequestStreamCommandCore), async);
}

void CARD_IdentifyBackup(s32 p0) {
    if ((s32)p0 == 0) {
        OS_Terminate();
    }
    CARDi_BeginBackupCommand(0, 0, 0);
    CARDi_IdentifyBackupCore(p0);
    CARDi_ExecuteTask((u32)CARDi_IdentifyBackupTask, 0);
}

s32 CARD_GetBackupType(void) {
    return *(u32 *)((u8 *)*(u32 *)cardi_common + 0x4);
}

s32 CARD_GetBackupSectorSize(void) {
    return *(u32 *)((u8 *)*(u32 *)cardi_common + 0x1c);
}

void CARD_WaitBackupAsync(void) {
    CARDi_WaitAsync();
}

void CARD_TryWaitBackupAsync(void) {
    CARDi_TryWaitAsync();
}

#pragma thumb reset

