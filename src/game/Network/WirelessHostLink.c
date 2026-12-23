#include <nitro/types.h>
#include "game/Network/WirelessHostLink.h"
#include "game/Menu/FrontEnd.h"
#include "game/Network/MultibootParent.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetSession.h"
#include "game/Network/WfcLink.h"
#include "game/Network/WfsShare.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/wm/wm_etc.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroSDK/wm/wm_system.h"

typedef struct UnkConn_02042434 UnkConn_02042434;
typedef struct UnkStruct_02047af0 UnkStruct_02047af0;
typedef struct UnkStruct_wl_WirelessHostLink_OnChildrenDisconnected UnkStruct_wl_WirelessHostLink_OnChildrenDisconnected;
typedef struct UnkStruct_wl_WirelessHostLink_OnDisabled UnkStruct_wl_WirelessHostLink_OnDisabled;
typedef struct UnkStruct_wl_WirelessHostLink_OnEntrySet UnkStruct_wl_WirelessHostLink_OnEntrySet;
typedef struct UnkStruct_wl_WirelessHostLink_OnGameInfoSet UnkStruct_wl_WirelessHostLink_OnGameInfoSet;
typedef struct UnkStruct_wl_WirelessHostLink_OnIndication UnkStruct_wl_WirelessHostLink_OnIndication;
typedef struct UnkStruct_wl_WirelessHostLink_OnMpEnded UnkStruct_wl_WirelessHostLink_OnMpEnded;
typedef struct UnkStruct_wl_WirelessHostLink_OnMpFrequencySet UnkStruct_wl_WirelessHostLink_OnMpFrequencySet;
typedef struct UnkStruct_wl_WirelessHostLink_OnParentEnded UnkStruct_wl_WirelessHostLink_OnParentEnded;
typedef struct UnkStruct_wl_WirelessHostLink_OnParentParameterSet UnkStruct_wl_WirelessHostLink_OnParentParameterSet;
typedef struct UnkStruct_wl_WirelessHostLink_OnPoweredOff UnkStruct_wl_WirelessHostLink_OnPoweredOff;
typedef struct UnkStruct_wl_WirelessHostLink_OnReset UnkStruct_wl_WirelessHostLink_OnReset;
typedef struct UnkStruct_wl_WirelessHostLink_OnWmInitialized UnkStruct_wl_WirelessHostLink_OnWmInitialized;
typedef struct UnkStruct_wl_WirelessHostLink_Update UnkStruct_wl_WirelessHostLink_Update;

struct UnkStruct_wl_WirelessHostLink_OnChildrenDisconnected {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnDisabled {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnEntrySet {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnGameInfoSet {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnIndication {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnMpEnded {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnMpFrequencySet {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnParentEnded {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnParentParameterSet {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnPoweredOff {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnReset {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessHostLink_OnWmInitialized {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_02047af0 {
    u16 state;
    u8 pad[2000 - 2];
};

struct UnkStruct_wl_WirelessHostLink_Update {
    u8 pad0[4];
    NetSession *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

/* w55: kind-1 wireless object (ctor WirelessHostLink_ctor), singleton gWirelessHostLink. */

#pragma thumb on

WirelessHostLink *WirelessHostLink_ctor(WirelessHostLink *p, u32 a, u32 b, u32 c) {
    NetLink_ctor((UnkStruct_0204323c *)p, 1, a, b, c);
    NetPacketHeap_ctor(((u8 *)&p->base.packetHeap), a, 0x2000);
    p->base.vtable = (const struct NetLink_vtbl *)(u32)&WirelessHostLink_vtable;
    gWirelessHostLink = p;
    p->wmError = 0;
    p->unk_31d0 = 0;
    p->isGameInfoPending = 0;
    p->isParentStarted = 0;
    p->isEntryOpen = 1;
    p->isShuttingDown = 0;
    p->isFinished = 0;
    p->isWmInited = 0;
    p->pendingSends = 0;
    p->recvBuffer = (void *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0x400, 0x20, 0x4f);
    p->sendBuffer = (void *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0x400, 0x20, 0x50);
    p->wmWork = (void *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0xf00, 0x20, 0x51);
    p->gameInfo = (NetGameInfo *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0x70, 0x20, 0x52);
    p->parentParam = (WMParentParam *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0x40, 0x20, 0x53);
    p->multibootParent = 0;
    p->isShutdownWhenEmpty = 1;
    p->isMpFrequencyPending = 0;
    return p;
}

UnkStruct_0204706c *WirelessHostLink_dtor(UnkStruct_0204706c *o) {
    o->vtbl = WirelessHostLink_vtable;
    NetHeap_Free((u8 *)o->unk8, o->unk31cc);
    NetHeap_Free((u8 *)o->unk8, o->unk31c8);
    NetHeap_Free((u8 *)o->unk8, o->unk31c4);
    NetHeap_Free((u8 *)o->unk8, o->unk31c0);
    NetHeap_Free((u8 *)o->unk8, o->unk31bc);
    gWirelessHostLink = 0;
    NetPacketHeap_dtor(o->unk3194);
    NetLink_dtorBase((NetLink *)o);

    return o;
}

void _ZdlPv(void *);

UnkStruct_020470d0 *WirelessHostLink_deletingDtor(UnkStruct_020470d0 *o) {
    o->vtbl = WirelessHostLink_vtable;
    NetHeap_Free((u8 *)o->unk8, o->unk31cc);
    NetHeap_Free((u8 *)o->unk8, o->unk31c8);
    NetHeap_Free((u8 *)o->unk8, o->unk31c4);
    NetHeap_Free((u8 *)o->unk8, o->unk31c0);
    NetHeap_Free((u8 *)o->unk8, o->unk31bc);
    gWirelessHostLink = 0;
    NetPacketHeap_dtor(o->unk3194);
    NetLink_dtorBase((NetLink *)o);
    _ZdlPv(o);
    return o;
}

s32 WirelessHostLink_GetLinkLevel(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x31d6);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())WM_GetLinkLevel)(t0, 0x31d6);
        return t1;
    }
    return 0;
}

s32 WirelessHostLink_IsFinished(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x31d5);
}

void WirelessHostLink_RequestInit(s32 p0, s32 p1, s32 p2) {
    MI_CpuFill8((void *)*(u32 *)((u8 *)p0 + 0x31c8), 0, 0x70);
    MI_CpuFill8((void *)*(u32 *)((u8 *)p0 + 0x31cc), 0, 0x40);
    s32 t0 = (s32)NetLink_NewDataMessage((u8 *)p0, 0, 1);
    *(u8 *)((u8 *)t0 + 0x4) = p1;
    *(u8 *)((u8 *)t0 + 0x5) = p2;
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessHostLink_RequestStartParent(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 1);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessHostLink_Shutdown(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 2);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessHostLink_RequestCloseEntry(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 3);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessHostLink_RequestOpenEntry(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 4);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

s32 WirelessHostLink_GetGameInfo(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x31c8);
}

void WirelessHostLink_RequestUpdateGameInfo(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 5);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, 0x28);
}

void WirelessHostLink_RequestSetMpFrequency(s32 p0, s32 p1) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 6);
    *(u8 *)((u8 *)t0 + 0x4) = p1;
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessHostLink_SendData(void *o, const void *src, u32 size, u32 x) {
    u8 *p;
    size = (size + 1) & ~1;
    p = ((u8 * (*)(void *, u32, u32))NetLink_NewDataMessage)(o, 7, size);
    MI_CpuCopy8(src, p + 4, size);
    NetLink_PostMessage(o, p, x);
}

void WirelessHostLink_SendPacket(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 v0 = 9;
    if ((s32)p2 == 0) {
        v0 = 8;
    }
    s32 t1 = ((s32 (*)())NetLink_NewDataMessage)(p0, v0, ((u32)*(u32 *)p1 >> 0x10));
    MI_CpuCopy8(p1, (void *)(t1 + 0x4), ((u32)*(u32 *)p1 >> 0x10));
    NetLink_PostMessage((NetLink *)p0, (void *)t1, p3);
}

s32 WirelessHostLink_IsEntryClosed(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x31d3) == 0) {
        return 1;
    }
    return 0;
}

#define SETERR_020472b8(o, r)              \
    if ((o)->f31a8 == 0) {                 \
        switch (r) {                       \
        case 0:                            \
        case 2:                            \
        case 5:                            \
        case 7:                            \
        case 9:                            \
        case 10:                           \
        case 11:                           \
        case 12:                           \
        case 13:                           \
        case 14:                           \
        case 15:                           \
            break;                         \
        default:                           \
            ((void (*)(u32, s32))NetEventQueue_PushSimple)((o)->fc, 0xf);   \
            (o)->f31a8 = (r);              \
            break;                         \
        }                                  \
    }

void WirelessHostLink_HandleMessage(UnkObj_020472b8 *o, UnkMsg_020472b8 *m)
{
    s32 r;
    s32 s;
    u32 len;
    NetPacketHeader *e;
    u32 h;

    if (o->f31d4 != 0) {
        return;
    }
    switch (m->f2) {
    case 0:
        ((void (*)(UnkObj_020472b8 *, BOOL, u16))WirelessHostLink_StartWireless)(o, ((u8 *)m)[4] != 0 ? TRUE : FALSE, ((u8 *)m)[5]);
        break;
    case 1:
        if (NetLink_GetState((u8 *)o) == 10) {
            o->f10 = 5;
            ((s32 (*)(void *, WMParentParam *))WM_SetParentParameter)(((void (*)(void))WirelessHostLink_OnParentParameterSet), o->f31cc);
            NetLink_WaitCallback((NetLink *)o, 1);
            r = ((s32 (*)(void *))WM_StartParent)(((void (*)(void))WirelessHostLink_OnParentEvent));
            if (r != 2) {
                SETERR_020472b8(o, r);
                o->f10 = 9;
                ((void (*)(UnkObj_020472b8 *))WirelessHostLink_StopWireless)(o);
            }
        }
        break;
    case 2:
        ((void (*)(UnkObj_020472b8 *))WirelessHostLink_StopWireless)(o);
        break;
    case 3:
        o->f31d3 = 0;
        if (WM_SetEntry((s32)((void (*)(void))WirelessHostLink_OnEntrySet), *(volatile u8 *)&o->f31d3) == 2) {
            NetLink_WaitCallback((NetLink *)o, 1);
        }
        break;
    case 4:
        o->f31d3 = 1;
        if (WM_SetEntry((s32)((void (*)(void))WirelessHostLink_OnEntrySet), *(volatile u8 *)&o->f31d3) == 2) {
            NetLink_WaitCallback((NetLink *)o, 1);
        }
        break;
    case 5:
        if (o->f31d2 != 0 && o->f31d1 == 0) {
            u8 fl = *(volatile u8 *)&o->f31d3;
            if (WM_SetGameInfo(((void (*)(void))WirelessHostLink_OnGameInfoSet), (const void *)o->f31c8, 0x70, o->f31cc->ggid, o->f31cc->tgid, fl) == 2) {
                o->f31d1 = 1;
                o->f31d0 = 0;
            }
        }
        break;
    case 6:
        o->f31d9 = ((u8 *)m)[4];
        o->f31d8 = 1;
        break;
    case 7:
        len = m->f0;
        if (NetSession_IsJoined((s32)o->f4)) {
            e = (NetPacketHeader *)NetPacketHeap_Alloc(o->f3194, len + 4);
            e->type = 0x37;
            e->size = len + 4;
            e->sender = 0;
            e->destination = WM_GetConnectedAIDs();
            MI_CpuCopy8(&m->hdr, e + 1, len);
            r = ((s32 (*)(void *, s32, void *, u16, u32, s32, s32))WM_SetMPDataToPortEx)(((void (*)(void))WirelessHostLink_OnDataSent), 0, e, e->size, WM_GetConnectedAIDs(), 0xc, 1);
            if (r != 2) {
                NetPacketHeap_Free(o->f3194, (s32)e);
                SETERR_020472b8(o, r);
            }
        }
        break;
    case 8:
        if (NetSession_IsJoined((s32)o->f4)) {
            e = (NetPacketHeader *)NetPacketHeap_Alloc(o->f3194, m->hdr.size);
            MI_CpuCopy8(&m->hdr, e, m->hdr.size);
            s = OS_DisableInterrupts();
            o->f31b8++;
            OS_RestoreInterrupts(s);
            { h = *(u32 *)&m->hdr; r = ((s32 (*)(void *, s32, void *, u16, u32, s32, s32))WM_SetMPDataToPortEx)(((void (*)(void))WirelessHostLink_OnDataSent), 0, e, (u16)(h >> 16), (u16)((h << 16) >> 28), 4, 0); }
            if (r != 2) {
                NetPacketHeap_Free(o->f3194, (s32)e);
                SETERR_020472b8(o, r);
                s = OS_DisableInterrupts();
                o->f31b8--;
                OS_RestoreInterrupts(s);
            }
        }
        break;
    case 9:
        if (NetSession_IsJoined((s32)o->f4)) {
            e = (NetPacketHeader *)NetPacketHeap_Alloc(o->f3194, m->hdr.size);
            MI_CpuCopy8(&m->hdr, e, m->hdr.size);
            { h = *(u32 *)&m->hdr; r = ((s32 (*)(void *, s32, void *, u16, u32, s32, s32))WM_SetMPDataToPortEx)(((void (*)(void))WirelessHostLink_OnDataSent), 0, e, (u16)(h >> 16), (u16)((h << 16) >> 28), 0xc, 1); }
            if (r != 2) {
                NetPacketHeap_Free(o->f3194, (s32)e);
                SETERR_020472b8(o, r);
            }
        }
        break;
    }
}

void WirelessHostLink_Update(WirelessHostLink *o) {
    if (o->isShuttingDown == 0) {
        if (NetLink_GetState((u8 *)o) == 5 && o->pendingSends == 0 && (o->base.wfsShare == 0 || !((BOOL (*)(u32))WfsShare_GetBusyBitmap)((u32)o->base.wfsShare)) &&
            *(volatile u32 *)((u8 *)o + 0x31b8) == 0) {
            NetSession_SendUpdate((*(UnkStruct_wl_WirelessHostLink_Update *)&o->base).h, (UnkConn_02042434 *)o);
        }
        if (NetSession_IsJoined((s32)(*(UnkStruct_wl_WirelessHostLink_Update *)&o->base).h) && o->isMpFrequencyPending != 0) {
            o->isMpFrequencyPending = 0;
            if (WM_SetMPFrequency(WirelessHostLink_OnMpFrequencySet, o->mpFrequency) == 2) {
                NetLink_WaitCallback((NetLink *)o, 1);
            }
        }
    }
}

void WirelessHostLink_OnWmInitialized(UnkStruct_wlmsg_WirelessHostLink_OnWmInitialized *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnWmInitialized *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
    WM_SetIndCallback((s32)WirelessHostLink_OnIndication);
}

#pragma thumb reset

/* w55: kind-1 wireless object (ctor WirelessHostLink_ctor), singleton gWirelessHostLink. */

static inline void LatchHostError(WirelessHostLink *p, u32 code) {
    if (p->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(u32)p->base.eventQueue, 0xf);
            p->wmError = code;
            break;
        }
    }
}

#pragma thumb on

void WirelessHostLink_OnChannelMeasured(UnkMsg_02047778 *m) {
    WirelessHostLink *p = gWirelessHostLink;
    u32 mask;
    s32 n;
    LatchHostError(p, m->code);
    if (m->fa < p->bestBusyRatio) {
        p->bestChannel = m->f8;
        p->bestBusyRatio = m->fa;
    }
    mask = WM_GetAllowedChannel();
    while (p->measuredChannel < 16 && !((1 << p->measuredChannel) & mask)) {
        p->measuredChannel++;
    }
    n = ++p->measuredChannel;
    if (n < 16) {
        WM_MeasureChannel(WirelessHostLink_OnChannelMeasured, 3, 0x11, n, 0x1e);
    } else {
        NetLink_SignalCallbackDone((s32)p);
    }
}

void WirelessHostLink_StartWireless(UnkObj_0204783c *o, BOOL a1, u16 a2)
{
    s32 r;
    BOOL ok;
    s32 m;

    o->f10 = 5;
    r = ((s32 (*)(u32, void *, s32))WM_Initialize)(o->f31c4, WirelessHostLink_OnWmInitialized, 2);
    if (r != 2) {
        if (o->f31a8 == 0) {
            switch (r) {
            case 0:
            case 2:
            case 5:
            case 7:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                break;
            default:
                NetEventQueue_PushSimple((u8 *)o->fc, 0xf);
                o->f31a8 = r;
                break;
            }
        }
        o->f10 = 1;
        NetEventQueue_PushSimple((u8 *)o->fc, 0);
        ok = FALSE;
    } else {
        ok = TRUE;
        NetLink_WaitCallback((NetLink *)o, 1);
        if (o->f31a8 != 0) {
            o->f10 = ok;
            NetEventQueue_PushSimple((u8 *)o->fc, 0);
            ok = FALSE;
        }
    }
    if (!ok) {
        return;
    }
    r = WM_GetAllowedChannel();
    if (r == 0x8000) {
        OS_Terminate();
    }
    if (r == 0) {
        o->f10 = 9;
        ((void (*)(UnkObj_0204783c *))WirelessHostLink_StopWireless)(o);
        ok = FALSE;
    } else {
        o->f31d6 = 1;
        o->f31ac = 0;
        o->f31b0 = 0;
        o->f31b4 = 0x65;
        m = WM_GetAllowedChannel();
        while (o->f31ac < 16 && !((1 << o->f31ac) & m)) {
            o->f31ac++;
        }
        o->f31ac++;
        WM_MeasureChannel(WirelessHostLink_OnChannelMeasured, 3, 0x11, o->f31ac, 0x1e);
        ok = TRUE;
        NetLink_WaitCallback((NetLink *)o, 1);
    }
    if (!ok) {
        return;
    }
    o->f31cc->userGameInfo = (u16 *)o->f31c8;
    o->f31cc->userGameInfoLength = 0x70;
    o->f31cc->ggid = 0x008002d2;
    if (o->f31dc != 0) {
        o->f31cc->tgid = o->f31dc->f38 + 1;
    } else {
        o->f31cc->tgid = WM_GetNextTgid();
    }
    o->f31cc->entryFlag = 1;
    o->f31cc->maxEntry = a2 - 1;
    o->f31cc->channel = o->f31b0;
    o->f31cc->beaconPeriod = WM_GetDispersionBeaconPeriod();
    o->f31cc->parentMaxSize = 0x160;
    o->f31cc->childMaxSize = 0x58;
    o->f10 = 10;
    if (o->f3190 != 0) {
        WfsShare_OnParentLinkReady(o->f3190);
    }
    if (a1 && NetLink_GetState((u8 *)o) == 10) {
        o->f10 = 5;
        WM_SetParentParameter((u32)WirelessHostLink_OnParentParameterSet, o->f31cc);
        NetLink_WaitCallback((NetLink *)o, 1);
        r = ((s32 (*)(void *))WM_StartParent)(WirelessHostLink_OnParentEvent);
        if (r != 2) {
            if (o->f31a8 == 0) {
                switch (r) {
                case 0:
                case 2:
                case 5:
                case 7:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    break;
                default:
                    NetEventQueue_PushSimple((u8 *)o->fc, 0xf);
                    o->f31a8 = r;
                    break;
                }
            }
            o->f10 = 9;
            ((void (*)(UnkObj_0204783c *))WirelessHostLink_StopWireless)(o);
        }
    }
}

void WirelessHostLink_OnParentParameterSet(UnkStruct_wlmsg_WirelessHostLink_OnParentParameterSet *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnParentParameterSet *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
}

void WirelessHostLink_OnParentEvent(s32 p0) {
    WirelessHostLink_HandleParentEvent((UnkStruct_wlhost *)*(u32 *)((u8 *)&gWirelessHostLink), (UnkEvent_020480c0 *)p0);
}

#pragma thumb reset

/* w55: kind-1 wireless object (ctor WirelessHostLink_ctor), singleton gWirelessHostLink. */

#pragma thumb on

void WirelessHostLink_StopWireless(WirelessHostLink *p) {
    UnkStruct_02047af0 st;
    s32 r;
    s32 i;

    if (p->multibootParent != 0) {
        while (MultibootParent_GetState((u8 *)(u32)p->multibootParent)) {
            OS_WaitVBlankIntr();
        }
    }
    NetSession_RemoveAllPlayers((NetSession *)(u32)p->base.session);
    WM_GetConnectedAIDs();
    st.state = 0;
    WM_ReadStatus((s32)&st);
    p->isShuttingDown = 1;
    if (st.state != 0) {
        do {
            switch (st.state) {
            case 9:
                if (WM_GetConnectedAIDs()) {
                    r = ((s32 (*)(void (*)(void), u32))WM_DisconnectChildren)(((void (*)(void))WirelessHostLink_OnChildrenDisconnected), WM_GetConnectedAIDs());
                } else {
                    r = WM_EndMP((s32)((void (*)(void))WirelessHostLink_OnMpEnded));
                }
                break;
            case 7:
                if (WM_GetConnectedAIDs()) {
                    r = ((s32 (*)(void (*)(void), u32))WM_DisconnectChildren)(((void (*)(void))WirelessHostLink_OnChildrenDisconnected), WM_GetConnectedAIDs());
                } else {
                    r = WM_EndParent((s32)((void (*)(void))WirelessHostLink_OnParentEnded));
                }
                break;
            case 2:
                r = WM_PowerOff((s32)((void (*)(void))WirelessHostLink_OnPoweredOff));
                break;
            case 1:
                r = WM_Disable((s32)((void (*)(void))WirelessHostLink_OnDisabled));
                break;
            default:
                r = ((s32 (*)(void (*)(void)))WM_Reset)(((void (*)(void))WirelessHostLink_OnReset));
                break;
            }
            if (r != 2) {
                LatchHostError(p, r);
                i = 0;
                while (r == 8) {
                    OS_Sleep(500);
                    r = ((s32 (*)(void (*)(void)))WM_Reset)(((void (*)(void))WirelessHostLink_OnReset));
                    if (++i > 10) {
                        OS_Terminate();
                    }
                }
                if (r != 2) {
                    r = ((s32 (*)(void (*)(void)))WM_Reset)(((void (*)(void))WirelessHostLink_OnReset));
                }
            }
            if (r == 2) {
                NetLink_WaitCallback((NetLink *)p, 1);
            } else {
                OS_Sleep(160);
            }
            st.state = 0;
            if (WM_ReadStatus((s32)&st) != 0) {
                break;
            }
        } while (st.state != 0);
    }
    if (st.state == 0) {
        p->isWmInited = 0;
        WM_Finish();
    }
    p->isFinished = 1;
}

void WirelessHostLink_OnChildrenDisconnected(UnkStruct_wlmsg_WirelessHostLink_OnChildrenDisconnected *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnChildrenDisconnected *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
}

void WirelessHostLink_OnMpEnded(UnkStruct_wlmsg_WirelessHostLink_OnMpEnded *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnMpEnded *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
}

void WirelessHostLink_OnParentEnded(UnkStruct_wlmsg_WirelessHostLink_OnParentEnded *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnParentEnded *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
}

void WirelessHostLink_OnPoweredOff(UnkStruct_wlmsg_WirelessHostLink_OnPoweredOff *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnPoweredOff *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
    g->isWmInited = 0;
}

void WirelessHostLink_OnDisabled(UnkStruct_wlmsg_WirelessHostLink_OnDisabled *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnDisabled *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
    g->isWmInited = 0;
}

void WirelessHostLink_OnReset(UnkStruct_wlmsg_WirelessHostLink_OnReset *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnReset *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
}

void WirelessHostLink_OnEntrySet(UnkStruct_wlmsg_WirelessHostLink_OnEntrySet *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnEntrySet *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
}

void WirelessHostLink_OnGameInfoSet(UnkStruct_wlmsg_WirelessHostLink_OnGameInfoSet *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnGameInfoSet *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    g->isGameInfoPending = 0;
}

void WirelessHostLink_OnMpFrequencySet(UnkStruct_wlmsg_WirelessHostLink_OnMpFrequencySet *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnMpFrequencySet *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
}

void WirelessHostLink_OnDataSent(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)&gWirelessHostLink);
    NetPacketHeap_Free((u8 *)(*(u32 *)((u8 *)&gWirelessHostLink) + 0x3194), *(u32 *)((u8 *)p0 + 0x14));
    s32 t1 = *(u16 *)((u8 *)p0 + 0xa);
    if (t1 == 4) {
        s32 t2 = ((s32 (*)())OS_DisableInterrupts)(t1);
        s32 t3 = (*(u32 *)((u8 *)t0 + 0x31b8) - 0x1);
        *(u32 *)((u8 *)t0 + 0x31b8) = t3;
        ((s32 (*)())OS_RestoreInterrupts)(t2, t3);
    }
}

void WirelessHostLink_OnIndication(UnkStruct_wlmsg_WirelessHostLink_OnIndication *msg) {
    WirelessHostLink *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->wmError == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnIndication *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    switch (msg->sub) {
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x17:
        break;
    case 0x16:
        if (g->wmError == 0) {
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessHostLink_OnIndication *)&g->base).unkc, 0xf);
            g->wmError = 8;
        }
        break;
    }
}

#pragma thumb reset

