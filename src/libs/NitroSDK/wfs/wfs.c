#include <nitro/types.h>
#include "libs/NitroSDK/wfs/wfs.h"
#include "game/Menu/ScriptManager.h"
#include "game/Network/WfsShare.h"
#include "libs/NitroSDK/fs/fs_api.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wfs/types.h"
#include "libs/NitroSDK/wfs/wfs_child.h"
#include "libs/NitroSDK/wfs/wfs_child_archive.h"
#include "libs/NitroSDK/wfs/wfs_parent.h"
#include "libs/NitroSDK/wfs/wfs_parent_rom.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct UnkCtx_02048aa4 UnkCtx_02048aa4;
typedef struct UnkFlags_02048aa4 UnkFlags_02048aa4;

struct UnkFlags_02048aa4 {
    u32 init : 1;
    u32 ready : 1;
    u32 connected : 1;
    u32 active : 1;
    u32 busy : 1;
};

struct UnkCtx_02048aa4 {
    u8 pad0[8];
    UnkFlags_02048aa4 fl;
    u8 padc[0x20 - 0xc];
    void (*cb)(u32 arg, s32 kind, void *info);
    u32 arg;
    u8 pad28[0x3c - 0x28];
    u32 port;
    u8 buf[0x440 - 0x40];
    u8 f440[0x474 - 0x440];
    u16 f474;
    u16 f476;
    u8 pad478[0x520 - 0x478];
    u8 mac[6];
    u8 pad526[0x5c8 - 0x526];
    u16 aid;
};

#pragma thumb on

u8 *WFSi_AllocAligned(UnkStruct_020485e8 *a, u32 size, u32 align) {
    u8 *p;
    u8 *res;
    align = (align + 3) & ~3;
    p = a->alloc(a->unk1c, align + ((size + (align - 1)) & ~(align - 1)), 0);
    if (p != NULL) {
        res = (u8 *)((align + (u32)p) & ~(align - 1));
        *(u32 *)(res - 4) = res - p;
    }
    return res;
}

void WFSi_FreeAligned(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x18))(*(u32 *)((u8 *)p0 + 0x1c), 0, ((s32)p1 - *(u32 *)((u8 *)p1 + -0x4)));
    }
}

void WFSi_SendCallback(UnkStruct_02048634 *a) {
    UnkStruct_02048634_s *s = a->s;
    WFSiPacket req;
    if (s->b1) {
        s->b4 = 0;
        if (s->b1 && s->b3 && !s->b4) {
            req.buffer = s->data40;
            req.mask = s->unk5c8 == 0 ? 0xfffe : 1;
            req.size = s->unk5c8 == 0 ? s->unk474 : s->unk476;
            s->fn20(s->unk24, 4, &req);
            if ((s32)req.size > 0) {
                s->b4 = WM_SetMPDataToPortEx(WFSi_SendCallback, s, req.buffer, *(volatile u32 *)&req.size, req.mask, s->unk3c, 3) == 2;
            }
        }
    }
}

void WFSi_PortCallback(UnkEvent_020486e4 *ev) {
    UnkCtx_020486e4 *ctx = ev->ctx;
    ScriptMessage info;
    WFSiPacket s;
    if (!ctx->ready || !ctx->active) {
        return;
    }
    info.message = ev->aid;
    MI_CpuCopy8(ev->mac, ((u8 *)&info.value), 6);
    info.wantsReply = ev->data;
    info.sender = ev->size;
    info.target = 1 << info.message;
    switch (ev->type) {
    case 7:
        ctx->cb(ctx->arg, 2, &info.message);
        break;
    case 9:
    case 0x1a:
        ctx->cb(ctx->arg, 3, &info.message);
        break;
    case 0x15:
        ctx->cb(ctx->arg, 5, &info);
        if (ctx->ready && ctx->active && !ctx->busy) {
            u32 mask = 1;
            s.buffer = ctx->buf;
            if (ctx->f5c8 == 0) {
                mask = 0xfffe;
            }
            s.mask = mask;
            s.size = ctx->f5c8 == 0 ? ctx->f474 : ctx->f476;
            ctx->cb(ctx->arg, 4, &s);
            if (s.size > 0) {
                ctx->busy = WM_SetMPDataToPortEx(WFSi_SendCallback, ctx, s.buffer, *(volatile s32 *)&s.size, s.mask, ctx->port, 3) == 2;
            }
        }
        break;
    }
}

void WFSi_InitCommon(void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg, u32 d, u32 size, void (*f)(void *, u32, void *)) {
    u32 lock;
    if (!FS_IsAvailable()) {
        FS_Init(-1);
    }
    lock = OS_DisableInterrupts();
    if (!sWFSiWork.b0) {
        sWFSiWork.heapAlloc = heapAlloc;
        sWFSiWork.heapArg = heapArg;
        sWFSiWork.self = &sWFSiWork;
        sWFSiWork.alloc = ((u8 * (*)(UnkStruct_02117860 *, u32, u32))WFSi_AllocAligned);
        sWFSiWork.free = ((void (*)(UnkStruct_02117860 *, void *))WFSi_FreeAligned);
        sWFSiWork.unk24 = sWFSiWork.alloc(&sWFSiWork, size, 0x20);
        if (sWFSiWork.unk24 == NULL) {
            OS_Terminate();
        }
        sWFSiWork.b0 = 1;
        sWFSiWork.unk0 = 0;
        sWFSiWork.cb = cb;
        sWFSiWork.b5 = 0;
        sWFSiWork.b1 = 0;
        sWFSiWork.b2 = 0;
        sWFSiWork.b3 = 0;
        sWFSiWork.b4 = 0;
        sWFSiWork.fn20 = f;
        sWFSiWork.unk3c = d;
        data_02117e20.unk8 = 0;
        data_02117ca0.unk34 = 0;
        data_02117ca0.unk36 = 0;
    }
    OS_RestoreInterrupts(lock);
}

void func_020488a4(void) {
}

void WFSi_ParentEventHandler(u32 a, u32 code, u32 b) {
    switch (code) {
    case 0:
        WFS_EndParentContext((WFSParentContext *)a);
        return;
    case 1:
        sWFSiWork.unk0 = 2;
        if (sWFSiWork.cb != NULL) {
            sWFSiWork.cb(0);
        }
        return;
    case 2:
        ((void (*)(u32, u32))WFS_CallParentConnectHook)(a, b);
        return;
    case 3:
        WFS_CallParentDisconnectHook(a, (u8 *)b);
        return;
    case 4:
        WFS_CallParentPacketSendHook((UnkStruct_020dd104 *)a, (WFSSection *)b);
        return;
    case 5:
        (*(u8 *)gWfsPacketReceived) = 1;
        WFS_CallParentPacketRecvHook(a, (u8 *)b);
        return;
    }
}

void WFSi_ChildReadyCallback(s32 p0, s32 p1) {
    if ((s32)p1 == 1) {
        ((s32 (*)())WFS_ReplaceRomArchive)();
        *(u32 *)((u8 *)&sWFSiWork) = 2;
        s32 t0 = *(u32 *)((u8 *)((u8 *)&sWFSiWork) + 0x4);
        if (t0 != 0) {
            ((s32 (*)())t0)(0, t0);
        }
    }
}

void WFSi_ChildEventHandler(u32 a, u32 code, u32 b) {
    switch (code) {
    case 0:
        WFS_EndChildContext((WFSChildContext *)a);
        return;
    case 1:
        WFSi_StartChildContext((UnkStruct_020ddb4c *)a, (const u32 *)b);
        return;
    case 2:
        ((void (*)(u32, u32))WFS_CallChildConnectHook)(a, b);
        return;
    case 3:
        ((void (*)(u32, u32))WFS_CallChildDisconnectHook)(a, b);
        return;
    case 4:
        WFS_CallChildPacketSendHook(a, (u8 *)b);
        return;
    case 5:
        WFS_CallChildPacketRecvHook((u8 *)a, (WFSPacketArg *)b);
        return;
    }
}

void WFS_InitParent(u32 d, void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg, u32 e, u32 f, u32 g) {
    void *p;
    WFSiPeer req;
    ((void (*)(void (*)(u32), void *(*)(u32, u32, u32), u32, u32, u32, void (*)(u32, u32, u32)))WFSi_InitCommon)(cb, heapAlloc, heapArg, d, 0xe2c, WFSi_ParentEventHandler);
    p = sWFSiWork.unk24;
    sWFSiWork.unk28 = p;
    WFS_InitParentContext(p, (u32)p, (u32)func_020488a4, (u32)data_0211786c, e);
    if (!WFS_AttachParentTable(p, (const char *)f, g)) {
        OS_Terminate();
    }
    sWFSiWork.unk0 = 1;
    sWFSiWork.b2 = 1;
    if (sWFSiWork.b1 && sWFSiWork.b2 && !sWFSiWork.b3) {
        req.aid = data_02117e20.unk8;
        MI_CpuCopy8(data_02117d80, req.mac, 6);
        sWFSiWork.fn20(sWFSiWork.unk24, 1, &req);
        sWFSiWork.b3 = 1;
    }
}

void WFS_InitChild(u32 d, void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg) {
    void *p;
    WFSiPeer req;
    ((void (*)(void (*)(u32), void *(*)(u32, u32, u32), u32, u32, u32, void (*)(u32, u32, u32)))WFSi_InitCommon)(cb, heapAlloc, heapArg, d, 0xa80, WFSi_ChildEventHandler);
    p = sWFSiWork.unk24;
    sWFSiWork.unk2c = p;
    WFS_InitChildContext(p, (u32)p, (u32)WFSi_ChildReadyCallback, (u32)data_0211786c);
    sWFSiWork.unk0 = 1;
    sWFSiWork.b2 = 1;
    if (sWFSiWork.b1 && sWFSiWork.b2 && !sWFSiWork.b3) {
        req.aid = data_02117e20.unk8;
        MI_CpuCopy8(data_02117d80, req.mac, 6);
        sWFSiWork.fn20(sWFSiWork.unk24, 1, &req);
        sWFSiWork.b3 = 1;
    }
}

void WFS_Start(void) {
    UnkCtx_02048aa4 *ctx = &(*(UnkCtx_02048aa4 *)&sWFSiWork);
    WFSiPeer peer;
    WFSiPacket s;
    u32 en = OS_DisableInterrupts();
    if ((*(UnkCtx_02048aa4 *)&sWFSiWork).fl.init && !(*(UnkCtx_02048aa4 *)&sWFSiWork).fl.ready) {
        if (((s32 (*)(u16, void (*)(void), void *))WM_SetPortCallback)(ctx->port, ((void (*)(void))WFSi_PortCallback), ctx)) {
            OS_Terminate();
        }
        if (WM_ReadStatus((s32)ctx->f440)) {
            OS_Terminate();
        }
        ctx->fl.ready = 1;
        if (ctx->fl.ready && ctx->fl.connected && !ctx->fl.active) {
            peer.aid = ctx->aid;
            MI_CpuCopy8(ctx->mac, peer.mac, 6);
            ctx->cb(ctx->arg, 1, &peer);
            ctx->fl.active = 1;
        }
        if (ctx->fl.ready && ctx->fl.active && !ctx->fl.busy) {
            s.buffer = ctx->buf;
            s.mask = ctx->aid == 0 ? 0xfffe : 1;
            s.size = ctx->aid == 0 ? ctx->f474 : ctx->f476;
            ctx->cb(ctx->arg, 4, &s);
            if (s.size > 0) {
                ctx->fl.busy = WM_SetMPDataToPortEx(((void (*)(void))WFSi_SendCallback), ctx, s.buffer, *(volatile s32 *)&s.size, s.mask, ctx->port, 3) == 2;
            }
        }
    }
    OS_RestoreInterrupts(en);
}

#pragma opt_propagation off

static inline void freeMem(void *ptr, UnkStruct_02117860 *a) {
    a->free(a->self, ptr);
}

void WFS_End(void) {
    u32 lock = OS_DisableInterrupts();
    UnkStruct_02117860 *p = &sWFSiWork;
    if (sWFSiWork.b0) {
        sWFSiWork.unk0 = 0;
        sWFSiWork.cb = NULL;
        p->b0 = 0;
        if (p->b1) {
            WM_SetPortCallback(p->unk3c, 0, 0);
            p->b1 = 0;
            p->unk5c8 = 0;
        }
        if (p->b2) {
            p->fn20(p->unk24, 0, NULL);
            sWFSiWork.unk28 = NULL;
            sWFSiWork.unk2c = NULL;
            p->b2 = 0;
        }
        freeMem(p->unk24, p);
    }
    OS_RestoreInterrupts(lock);
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

s32 WFS_GetStatus(void) {
    return *(u32 *)((u8 *)&sWFSiWork);
}

s32 WFS_GetCurrentBitmap(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWFSiWork) + 0x28);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x474);
    }
    return 0;
}

s32 WFS_GetSyncBitmap(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWFSiWork) + 0x28);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x47c);
    }
    return 0;
}

s32 WFS_GetBusyBitmap(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWFSiWork) + 0x28);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x478);
    }
    return 0;
}

s32 WFS_GetPacketSize(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWFSiWork) + 0x28);
    if (t0 != 0) {
        s32 t1 = WFSi_GetParentPacketSize(t0);
        return t1;
    }
    return 0;
}

void WFS_SetPacketSize(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWFSiWork) + 0x28);
    if (t0 != 0) {
        WFSi_SetParentPacketSize(t0, p0);
    }
}

void WFS_EnableSync(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWFSiWork) + 0x28);
    if (t0 != 0) {
        WFSi_SetParentSyncBitmap(t0, p0);
    }
}

#pragma thumb reset

