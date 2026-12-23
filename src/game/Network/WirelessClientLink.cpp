// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/WirelessClientLink.h"
#include "engine/Core/DebugMenu.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Network/NetErrorScreen.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetSession.h"
#include "game/Network/WfcLink.h"
#include "game/Network/WfsShare.h"
#include "game/Network/WirelessHostLink.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/NitroSDK/mb/mb_common.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroSDK/wm/wm_system.h"

typedef struct UnkBoot_02046d10 UnkBoot_02046d10;
typedef struct UnkConn_02042434 UnkConn_02042434;
typedef struct UnkEvt_02045df8 UnkEvt_02045df8;
typedef struct UnkEvt_020462b8 UnkEvt_020462b8;
typedef struct UnkStruct_wl_WirelessClientLink_ForceError UnkStruct_wl_WirelessClientLink_ForceError;
typedef struct UnkStruct_wl_WirelessClientLink_OnDisabled UnkStruct_wl_WirelessClientLink_OnDisabled;
typedef struct UnkStruct_wl_WirelessClientLink_OnDisconnectDone UnkStruct_wl_WirelessClientLink_OnDisconnectDone;
typedef struct UnkStruct_wl_WirelessClientLink_OnMpEnded UnkStruct_wl_WirelessClientLink_OnMpEnded;
typedef struct UnkStruct_wl_WirelessClientLink_OnPoweredOff UnkStruct_wl_WirelessClientLink_OnPoweredOff;
typedef struct UnkStruct_wl_WirelessClientLink_OnReset UnkStruct_wl_WirelessClientLink_OnReset;
typedef struct UnkStruct_wl_WirelessClientLink_OnScanEnded UnkStruct_wl_WirelessClientLink_OnScanEnded;
typedef struct UnkStruct_wl_WirelessClientLink_OnWmInitialized UnkStruct_wl_WirelessClientLink_OnWmInitialized;
typedef struct UnkStruct_wlent UnkStruct_wlent;
typedef struct UnkTmp_02046d10 UnkTmp_02046d10;

struct UnkEvt_020462b8 {
    u16 type;
    u8 data[0x7ce];
};

struct UnkStruct_wl_WirelessClientLink_ForceError {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wlent {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[0x53 - 8];
    u8 flags53;
    u8 pad54[4];
    u8 data58[0x70];
};

struct UnkStruct_wl_WirelessClientLink_OnDisabled {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessClientLink_OnDisconnectDone {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessClientLink_OnMpEnded {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessClientLink_OnPoweredOff {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessClientLink_OnReset {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessClientLink_OnScanEnded {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkStruct_wl_WirelessClientLink_OnWmInitialized {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
};

struct UnkTmp_02046d10 {
    u8 pad0[0x48];
    u16 f48;
    u8 pad4a[0xc0 - 0x4a];
};

struct UnkBoot_02046d10 {
    u16 type;
    u8 bss[0xc0];
};

struct UnkEvt_02045df8 {
    u16 type;
    u8 data[0x7ce];
};

extern "C" void _ZdlPv(void *p);

/* w55: child-side wireless object (ctor WirelessClientLink_ctor), singleton gWirelessClientLink. */

#pragma thumb on

WirelessClientLink *WirelessClientLink_ctor(WirelessClientLink *p, u32 a, u32 b, u32 c) {
    u32 i;
    NetLink_ctor((UnkStruct_0204323c *)p, 2, a, b, c);
    NetPacketHeap_ctor(((u8 *)&p->base.packetHeap), a, 0x2000);
    p->base.vtable = (const struct NetLink_vtbl *)(u32)&WirelessClientLink_vtable;
    gWirelessClientLink = p;
    ((void (*)(u32, void *, void *, void *, s32, s32))DebugMenu_AddInt)(gDebugMenu, &sNetSendDelay, &data_021082a0, &data_021082b0, 1, 0);
    p->wmError = 0;
    p->isHostsChanged = 0;
    p->pendingSends = 0;
    p->isDisconnected = 0;
    p->hasConnectFailed = 0;
    p->isShuttingDown = 0;
    p->isFinished = 0;
    p->isScanRepeated = 0;
    p->isScanPending = 0;
    p->isWmInited = 0;
    p->unk_3f0c = 1;
    MIi_CpuClearFast(0, p->hosts, 0xc80);
    for (i = 0; i < 16; i++) {
        p->hostList[i] = &p->hosts[i];
    }
    p->hostCount = 0;
    p->isHostsChanged = 1;
    p->wmWork = (void *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0xf00, 0x20, 0x4a);
    p->scanBuffer = (void *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0x400, 0x20, 0x4b);
    p->recvBuffer = (void *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0x400, 0x20, 0x4c);
    p->sendBuffer = (void *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0x400, 0x20, 0x4d);
    p->connectBss = (WMBssDesc *)NetHeap_AllocAligned((NetHeap *)(u32)p->base.heap, 0xc0, 0x20, 0x4e);
    p->lastHostId = *(vu32 *)DSSHARED(0x02fffc3c);
    return p;
}

UnkStruct_020454f4 *WirelessClientLink_dtor(UnkStruct_020454f4 *o) {
    o->vtbl = WirelessClientLink_vtable;
    NetHeap_Free((u8 *)o->unk8, o->unk3efc);
    NetHeap_Free((u8 *)o->unk8, o->unk31b8);
    NetHeap_Free((u8 *)o->unk8, o->unk31b4);
    NetHeap_Free((u8 *)o->unk8, o->unk31b0);
    NetHeap_Free((u8 *)o->unk8, o->unk31ac);
    gWirelessClientLink = 0;
    NetPacketHeap_dtor(o->unk3194);
    NetLink_dtorBase((NetLink *)o);

    return o;
}

UnkStruct_020454f4 *WirelessClientLink_deletingDtor(UnkStruct_020454f4 *o) {
    o->vtbl = WirelessClientLink_vtable;
    NetHeap_Free((u8 *)o->unk8, o->unk3efc);
    NetHeap_Free((u8 *)o->unk8, o->unk31b8);
    NetHeap_Free((u8 *)o->unk8, o->unk31b4);
    NetHeap_Free((u8 *)o->unk8, o->unk31b0);
    NetHeap_Free((u8 *)o->unk8, o->unk31ac);
    gWirelessClientLink = 0;
    NetPacketHeap_dtor(o->unk3194);
    NetLink_dtorBase((NetLink *)o);
    _ZdlPv(o);
    return o;
}

s32 WirelessClientLink_GetLinkLevel(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x3f16);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))WM_GetLinkLevel)(t0, 0x3f16);
        return t1;
    }
    return 0;
}

s32 WirelessClientLink_IsFinished(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x3f15);
}

void WirelessClientLink_RequestInit(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 0);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessClientLink_Shutdown(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 1);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessClientLink_RequestConnect(s32 p0, s32 p1) {
    s32 t0 = (s32)NetLink_NewDataMessage((u8 *)p0, 3, 4);
    *(u32 *)((u8 *)t0 + 0x4) = p1;
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessClientLink_RequestDisconnect(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 4);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WirelessClientLink_SendData(void *o, const void *src, u32 size, u32 x) {
    u8 *p;
    size = (size + 1) & ~1;
    p = ((u8 * (*)(void *, u32, u32))NetLink_NewDataMessage)(o, 5, size);
    MI_CpuCopy8(src, p + 4, size);
    NetLink_PostMessage((NetLink *)o, p, x);
}

void WirelessClientLink_SendPacket(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 v0 = 8;
    if ((s32)p2 == 0) {
        v0 = 7;
    }
    s32 t1 = ((s32 (*)(...))NetLink_NewDataMessage)(p0, v0, ((u32)*(u32 *)p1 >> 0x10));
    MI_CpuCopy8(p1, (void *)(t1 + 0x4), ((u32)*(u32 *)p1 >> 0x10));
    NetLink_PostMessage((NetLink *)p0, (void *)t1, p3);
}

BOOL WirelessClientLink_GetFirstHost(WirelessClientLink *o, u32 *idx, void *buf, u32 *out4, u8 *outA, u8 *outB) {
    BOOL ret = FALSE;
    u32 lock = OS_DisableInterrupts();
    UnkStruct_wlent *e;
    if (o->hostCount != 0) {
        *idx = 0;
        e = (UnkStruct_wlent *)o->hostList[0];
        MIi_CpuCopyFast(e->data58, buf, 0x70);
        *out4 = e->unk4;
        *outA = !(e->flags53 & 1);
        *outB = (e->flags53 & 2) ? 1 : 0;
        ret = TRUE;
    }
    OS_RestoreInterrupts(lock);
    return ret;
}

BOOL WirelessClientLink_GetNextHost(WirelessClientLink *o, u32 *idx, void *buf, u32 *out4, u8 *outA, u8 *outB) {
    BOOL ret = FALSE;
    u32 lock = OS_DisableInterrupts();
    u32 i = *idx + 1;
    UnkStruct_wlent *e;
    if (i < o->hostCount) {
        *idx = i;
        e = (UnkStruct_wlent *)o->hostList[i];
        MIi_CpuCopyFast(e->data58, buf, 0x70);
        *out4 = e->unk4;
        *outA = !(e->flags53 & 1);
        *outB = (e->flags53 & 2) ? 1 : 0;
        ret = TRUE;
    }
    OS_RestoreInterrupts(lock);
    return ret;
}

static inline BOOL IsMode2_02045798(void) {
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

static inline void Reset_02045798(UnkObj_02045798 *o) {
    u32 i;
    o->f3f12 = 0;
    o->f3f13 = 0;
    o->f3f18 = 1;
    o->f3f13 = 0;
    MIi_CpuClearFast(0, o->buf, sizeof(o->buf));
    for (i = 0; i < 16; i++) {
        o->bufp[i] = o->buf[i];
    }
    o->f3ef0 = 0;
    o->f322c = 1;
    o->f10 = 2;
    ((void (*)(UnkObj_02045798 *))WirelessClientLink_StartScan)(o);
}

static inline void Error_02045798(UnkObj_02045798 *o, s32 r) {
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
        if (IsMode2_02045798()) {
            NetErrorScreen_Show(0);
        }
        NetEventQueue_PushSimple((u8 *)o->fc, 0xf);
        o->f31a8 = r;
        break;
    }
}

void WirelessClientLink_HandleMessage(UnkObj_02045798 *o, const UnkEvt_02045798 *e) {
    s32 r;
    u16 st;
    u32 len;
    UnkPkt_02045798 *p;
    u32 ie;

    if (o->f3f14 != 0) {
        return;
    }
    switch (e->type) {
    case 0:
        if (!((BOOL (*)(UnkObj_02045798 *))WirelessClientLink_InitWm)(o)) {
            break;
        }
        st = ((u16 (*)(void))WM_GetAllowedChannel)();
        if (st == 0x8000) {
            OS_Terminate();
        }
        if (st == 0) {
            o->f10 = 9;
            ((void (*)(UnkObj_02045798 *, s32))WirelessClientLink_StopWireless)(o, 1);
            return;
        }
        Reset_02045798(o);
        return;
    case 1:
        ((void (*)(UnkObj_02045798 *, s32))WirelessClientLink_StopWireless)(o, 1);
        return;
    case 2:
        Reset_02045798(o);
        return;
    case 3:
        ((void (*)(UnkObj_02045798 *, u32))WirelessClientLink_ConnectToHost)(o, *(u32 *)&e->pkt);
        return;
    case 4:
        o->f10 = 8;
        r = WM_Disconnect((void *)((void (*)(void))WirelessClientLink_OnDisconnectDone), 0);
        if (r != 2) {
            if (o->f31a8 == 0) {
                Error_02045798(o, r);
            }
            ((void (*)(UnkObj_02045798 *, s32))WirelessClientLink_StopWireless)(o, 1);
        } else {
            NetLink_WaitCallback((NetLink *)o, 1);
            Reset_02045798(o);
        }
        NetSession_Leave((u8 *)o->f4);
        return;
    case 5:
        len = e->len;
        if (!NetSession_IsJoined((s32)o->f4)) {
            return;
        }
        p = (UnkPkt_02045798 *)NetPacketHeap_Alloc(o->heap, len + 4);
        p->hdr.type = 0x37;
        p->hdr.size = len + 4;
        p->hdr.a = o->f3f04;
        p->hdr.b = NetSession_GetRemotePlayerMask((u8 *)o->f4);
        MI_CpuCopy8(&e->pkt, p->data, len);
        r = WM_SetMPDataToPortEx((void *)((void (*)(void))WirelessClientLink_OnDataSent), 0, (u16 *)p, p->hdr.size, ((u16 (*)(void))WM_GetConnectedAIDs)(), 0xc, 1);
        if (r == 2) {
            return;
        }
        NetPacketHeap_Free(o->heap, (s32)p);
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
                if (IsMode2_02045798()) {
                    NetErrorScreen_Show(0);
                }
                NetEventQueue_PushSimple((u8 *)o->fc, 0xf);
                o->f31a8 = r;
                return;
            }
            break;
        }
        return;
    case 6:
        break;
    default:
        break;
    case 7:
        if (!NetSession_IsJoined((s32)o->f4)) {
            return;
        }
        p = (UnkPkt_02045798 *)NetPacketHeap_Alloc(o->heap, e->pkt.hdr.size);
        MI_CpuCopy8(&e->pkt, p, e->pkt.hdr.size);
        ie = OS_DisableInterrupts();
        o->f3f08++;
        OS_RestoreInterrupts(ie);
        r = WM_SetMPDataToPortEx((void *)((void (*)(void))WirelessClientLink_OnDataSent), 0, (u16 *)p, e->pkt.hdr.size, ((u16 (*)(void))WM_GetConnectedAIDs)(), 4, 0);
        if (r == 2) {
            return;
        }
        NetPacketHeap_Free(o->heap, (s32)p);
        if (o->f31a8 == 0) {
            Error_02045798(o, r);
        }
        ie = OS_DisableInterrupts();
        o->f3f08--;
        OS_RestoreInterrupts(ie);
        return;
    case 8:
        if (!NetSession_IsJoined((s32)o->f4)) {
            return;
        }
        p = (UnkPkt_02045798 *)NetPacketHeap_Alloc(o->heap, e->pkt.hdr.size);
        MI_CpuCopy8(&e->pkt, p, e->pkt.hdr.size);
        r = WM_SetMPDataToPortEx((void *)((void (*)(void))WirelessClientLink_OnDataSent), 0, (u16 *)p, e->pkt.hdr.size, ((u16 (*)(void))WM_GetConnectedAIDs)(), 0xc, 1);
        if (r == 2) {
            return;
        }
        NetPacketHeap_Free(o->heap, (s32)p);
        if (o->f31a8 == 0) {
            Error_02045798(o, r);
        }
        return;
    }
}

void WirelessClientLink_Update(WirelessClientLink *o) {
    if (o->isShuttingDown == 0) {
        LoadingScreen_CheckLid();
        if (NetLink_GetState((u8 *)o) == 4 && o->pendingSends == 0 && *(volatile u32 *)((u8 *)o + 0x3f08) == 0) {
            NetSession_SendUpdate((NetSession *)(u32)o->base.session, (UnkConn_02042434 *)o);
        }
    }
}

#pragma thumb reset

/* w55: shared error-latch inline for UnkStruct_wlchild. */
/* w55: child-side wireless object (ctor WirelessClientLink_ctor), singleton gWirelessClientLink. */

static inline BOOL IsMultiBootChild(void) {
    if (*(vu16 *)DSSHARED(0x02fffc40) == 2) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static inline void LatchError(WirelessClientLink *p, u32 code) {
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
            if (IsMultiBootChild()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(u32)p->base.eventQueue, 0xf);
            p->wmError = code;
            break;
        }
    }
}

#pragma thumb on

BOOL WirelessClientLink_InitWm(WirelessClientLink *p) {
    u32 r;
    p->isDisconnected = 0;
    p->hasConnectFailed = 0;
    p->base.state = 2;
    r = ((u32 (*)(u32, void (*)(void), s32))WM_Initialize)((u32)p->wmWork, ((void (*)(void))WirelessClientLink_OnWmInitialized), 2);
    if (r != 2) {
        LatchError(p, r);
        p->base.state = 1;
        NetEventQueue_PushSimple((u8 *)(u32)p->base.eventQueue, 0);
        return FALSE;
    }
    NetLink_WaitCallback((NetLink *)p, 1);
    if (p->wmError) {
        p->base.state = 1;
        NetEventQueue_PushSimple((u8 *)(u32)p->base.eventQueue, 0);
        return FALSE;
    }
    if (p->base.wfsShare) {
        WfsShare_OnChildLinkReady((u8 *)(u32)p->base.wfsShare);
    }
    p->isWmInited = 1;
    return TRUE;
}

static inline BOOL check_mode2(void) {
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void WirelessClientLink_OnWmInitialized(UnkStruct_wlmsg_WirelessClientLink_OnWmInitialized *msg) {
    WirelessClientLink *g = gWirelessClientLink;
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
            if (check_mode2()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessClientLink_OnWmInitialized *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
    WM_SetIndCallback((s32)WirelessClientLink_OnIndication);
}

static inline BOOL IsMode2_02045df8(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void WirelessClientLink_StopWireless(WirelessClientLink *o, s32 wait)
{
    UnkEvt_02045df8 evt;
    s32 r;
    s32 n;

    o->isScanRepeated = 0;
    NetSession_RemoveAllPlayers(o->base.session);
    while (o->isScanPending != 0) {
        OS_Sleep(0x10);
    }
    evt.type = 0;
    WM_ReadStatus((s32)&evt);
    o->isShuttingDown = 1;
    while (evt.type != 0) {
        switch (evt.type) {
        case 10:
            r = WM_EndMP((s32)WirelessClientLink_OnMpEnded);
            break;
        case 8:
            r = WM_Disconnect((void *)WirelessClientLink_OnDisconnectDone, 0);
            break;
        case 5:
            r = WM_EndScan((s32)WirelessClientLink_OnScanEnded);
            break;
        case 2:
            r = WM_PowerOff((s32)WirelessClientLink_OnPoweredOff);
            break;
        case 1:
            r = WM_Disable((s32)WirelessClientLink_OnDisabled);
            break;
        case 0:
        case 3:
        case 4:
        case 6:
        case 7:
        case 9:
        default:
            r = WM_Reset((s32)WirelessClientLink_OnReset);
            break;
        }
        if (r != 2) {
            if (o->wmError == 0) {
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
                    if (IsMode2_02045df8()) {
                        NetErrorScreen_Show(0);
                    }
                    NetEventQueue_PushSimple((u8 *)(u32)o->base.eventQueue, 0xf);
                    o->wmError = r;
                    break;
                }
            }
            n = 0;
            while (r == 8) {
                if (wait) {
                    OS_Sleep(500);
                } else {
                    OS_YieldThread();
                }
                r = WM_Reset((s32)WirelessClientLink_OnReset);
                n++;
                if (n > 10 && !IsMode2_02045df8()) {
                    OS_Terminate();
                }
            }
            if (r != 2) {
                r = WM_Reset((s32)WirelessClientLink_OnReset);
            }
        }
        if (r == 2) {
            NetLink_WaitCallback((NetLink *)o, wait);
        } else if (wait) {
            OS_Sleep(0xa0);
        } else {
            OS_YieldThread();
        }
        evt.type = 0;
        if (WM_ReadStatus((s32)&evt) != 0) {
            break;
        }
    }
    if (evt.type == 0) {
        WM_Finish();
        o->isWmInited = 0;
    }
    o->isFinished = 1;
}

void WirelessClientLink_OnMpEnded(UnkStruct_wlmsg_WirelessClientLink_OnMpEnded *msg) {
    WirelessClientLink *g = gWirelessClientLink;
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
            if (check_mode2()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessClientLink_OnMpEnded *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);

}

void WirelessClientLink_OnDisconnectDone(UnkStruct_wlmsg_WirelessClientLink_OnDisconnectDone *msg) {
    WirelessClientLink *g = gWirelessClientLink;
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
            if (check_mode2()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessClientLink_OnDisconnectDone *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);

}

void WirelessClientLink_OnScanEnded(UnkStruct_wlmsg_WirelessClientLink_OnScanEnded *msg) {
    WirelessClientLink *g = gWirelessClientLink;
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
            if (check_mode2()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessClientLink_OnScanEnded *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);

}

void WirelessClientLink_OnPoweredOff(UnkStruct_wlmsg_WirelessClientLink_OnPoweredOff *msg) {
    WirelessClientLink *g = gWirelessClientLink;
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
            if (check_mode2()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessClientLink_OnPoweredOff *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
    g->isWmInited = 0;

}

void WirelessClientLink_OnDisabled(UnkStruct_wlmsg_WirelessClientLink_OnDisabled *msg) {
    WirelessClientLink *g = gWirelessClientLink;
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
            if (check_mode2()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessClientLink_OnDisabled *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);
    g->isWmInited = 0;

}

void WirelessClientLink_OnReset(UnkStruct_wlmsg_WirelessClientLink_OnReset *msg) {
    WirelessClientLink *g = gWirelessClientLink;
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
            if (check_mode2()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessClientLink_OnReset *)&g->base).unkc, 0xf);
            g->wmError = code;
            break;
        }
    }
    NetLink_SignalCallbackDone((s32)g);

}

#pragma thumb reset

/* The byte-offset form keeps o + i * 4 as the base; o->f3eb0[i] folds the field offset into it. */
#define ENTP_020462b8(o, i) (*(UnkEnt_020462b8 **)((u8 *)(o) + (i) * 4 + 0x3eb0))

#pragma thumb on

static inline BOOL IsMode2_020462b8(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void WirelessClientLink_ConnectToHost(UnkObj_020462b8 *o, u32 id)
{
    UnkEvt_020462b8 evt;
    s32 cnt;
    s32 r;
    u32 i;
    u32 n;
    BOOL found;

    o->f3f18 = 0;
    while (o->f3f19 != 0) {
        OS_Sleep(4);
    }
    r = WM_EndScan((s32)WirelessClientLink_OnScanEnded);
    if (r != 3) {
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
                    if (IsMode2_020462b8()) {
                        NetErrorScreen_Show(0);
                    }
                    NetEventQueue_PushSimple((u8 *)o->fc, 0xf);
                    o->f31a8 = r;
                    break;
                }
            }
            return;
        }
        NetLink_WaitCallback((NetLink *)o, 1);
    }
    WM_ReadStatus((s32)&evt);
    o->f10 = 3;
    found = FALSE;
    o->f3ef8 = 0;
    o->f3ef4 = 0;
    for (i = 0; i < o->f3ef0; i++) {
        if (id == ENTP_020462b8(o, i)->f4) {
            o->f3ef8 = id;
            o->f3ef4 = i;
            MI_CpuCopy8(ENTP_020462b8(o, i)->data8, o->f3efc, 0xc0);
            MI_CpuCopy8(ENTP_020462b8(o, i)->data8 + 0x50, o->f31bc, 0x70);
            found = TRUE;
            break;
        }
    }
    if (!found) {
        o->f3f12 = 0;
        o->f3f13 = 0;
        o->f3f18 = 1;
        o->f3f13 = 0;
        MIi_CpuClearFast(0, o->f3230, sizeof(o->f3230));
        for (i = 0; i < 16; i++) {
            o->f3eb0[i] = &o->f3230[i];
        }
        o->f3ef0 = 0;
        o->f322c = 1;
        o->f10 = 2;
        WirelessClientLink_StartScan((WirelessClientLink *)o);
        return;
    }
    cnt = IsMode2_020462b8() ? 0x3c : 1;
    while (cnt > 0 && NetLink_GetState((u8 *)o) != 4) {
        o->f3f13 = 0;
        r = WM_StartConnectEx((void *)WirelessClientLink_OnConnect, (u16 *)o->f3efc, 0, 1, 0);
        if (r != 2 && o->f31a8 == 0) {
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
                if (IsMode2_020462b8()) {
                    NetErrorScreen_Show(0);
                }
                NetEventQueue_PushSimple((u8 *)o->fc, 0xf);
                o->f31a8 = r;
                break;
            }
        }
        while (o->f3f13 == 0 && o->f3f12 == 0 && NetLink_GetState((u8 *)o) != 4) {
            OS_Sleep(4);
        }
        if (o->f3f13 != 0 || o->f3f12 != 0) {
            cnt--;
            if (WM_Reset((s32)WirelessClientLink_OnReset) == 2) {
                NetLink_WaitCallback((NetLink *)o, 1);
            }
            OS_Sleep(100);
        }
    }
    if (o->f3f13 != 0 || o->f3f12 != 0) {
        if (IsMode2_020462b8()) {
            NetErrorScreen_Show(0);
        }
        NetEventQueue_PushSimple((u8 *)o->fc, 5);
    }
}

void WirelessClientLink_OnConnect(s32 p0) {
    WirelessClientLink_HandleConnect((WirelessClientLink *)*(u32 *)((u8 *)&gWirelessClientLink), (UnkMsg_0204695c *)p0);
}

void WirelessClientLink_OnDataSent(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)&gWirelessClientLink);
    NetPacketHeap_Free((u8 *)(*(u32 *)((u8 *)&gWirelessClientLink) + 0x3194), *(u32 *)((u8 *)p0 + 0x14));
    s32 t1 = *(u16 *)((u8 *)p0 + 0xa);
    if (t1 == 4) {
        s32 t2 = ((s32 (*)(...))OS_DisableInterrupts)(t1);
        s32 t3 = (*(u32 *)((u8 *)t0 + 0x3f08) - 0x1);
        *(u32 *)((u8 *)t0 + 0x3f08) = t3;
        ((s32 (*)(...))OS_RestoreInterrupts)(t2, 0x3f08, t3);
    }
}

#pragma thumb reset

/* w55: shared error-latch inline for UnkStruct_wlchild. */
/* w55: child-side wireless object (ctor WirelessClientLink_ctor), singleton gWirelessClientLink. */

#pragma thumb on

void WirelessClientLink_OnIndication(UnkMsg_020465d8 *m) {
    WirelessClientLink *p = gWirelessClientLink;
    LatchError(p, m->code);
    switch (m->type) {
    case 0x16:
        LatchError(p, 8);
        break;
    case 0x10:
        MI_CpuCopy8(m->data, ((u8 *)&p->hostGameInfo), 0x70);
        break;
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x17:
        break;
    }
}

static inline u32 Now_020466b4(void)
{
    return *(vu32 *)DSSHARED(0x02fffc3c);
}

static inline BOOL IsMode2_020466b4(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

static inline void Prune_020466b4(WirelessClientLink *o, u32 now)
{
    u32 i;
    s32 s;
    WirelessHostEntry *tmp;

    for (i = 0; i < o->hostCount; i++) {
        if (now - o->hostList[i]->lastSeenFrame > 900) {
            s = OS_DisableInterrupts();
            if (i + 1 < 16) {
                tmp = o->hostList[i];
                MIi_CpuCopy32(&o->hostList[i + 1], &o->hostList[i], (15 - i) * 4);
                o->hostList[15] = tmp;
            }
            o->hostCount--;
            OS_RestoreInterrupts(s);
        }
    }
}

static inline BOOL CheckA_020466b4(UnkBss_020466b4 *p)
{
    u16 t = p->f3c;
    if (t >= 0x10 && t <= 0x80 && t == p->f4a + 0x10 && p->f40 == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL CheckB_020466b4(UnkBss_020466b4 *p)
{
    BOOL r = FALSE;
    if (CheckA_020466b4(p) && p->f0 == ((u32)(p->f3c + 1) + 0x40) >> 1) {
        r = TRUE;
    }
    return r;
}

static inline BOOL IsMatch_020466b4(WirelessClientLink *o, UnkBss_020466b4 *p)
{
    BOOL r = FALSE;
    if (CheckB_020466b4(p) && p->f44 == 0x008002d2) {
        r = TRUE;
    }
    if (r && o->isTgidFiltered != 0) {
        r = p->f48 == o->parentTgid ? TRUE : FALSE;
    }
    return r;
}

extern "C" void WirelessClientLink_HandleScan(WirelessClientLink *o, UnkMsg_020466b4 *m)
{
    u16 t;
    s32 i;
    u32 now;
    BOOL ok;
    UnkBss_020466b4 *p;

    o->isScanPending = 0;
    t = m->f2;
    if (o->wmError == 0) {
        switch (t) {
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
            if (IsMode2_020466b4()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(u32)o->base.eventQueue, 0xf);
            o->wmError = t;
            break;
        }
    }
    if (m->f2 == 1) {
        if (o->isScanRepeated != 0) {
            WirelessClientLink_StartScan(o);
        }
        return;
    }
    now = Now_020466b4();
    switch (m->f8) {
    case 4:
        if (o->isScanRepeated != 0) {
            Prune_020466b4(o, now);
            WirelessClientLink_StartScan(o);
        }
        break;
    case 5:
        DC_InvalidateRange(o->scanBuffer, 0x400);
        for (i = 0; i < m->fe; i++) {
            p = m->f10[i];
            ok = IsMatch_020466b4(o, p);
            if (ok) {
                WirelessClientLink_AddHost((UnkStruct_wlchild *)o, (UnkInfo_02046c30 *)p, now);
            }
        }
        Prune_020466b4(o, now);
        if (o->isScanRepeated != 0) {
            WirelessClientLink_StartScan(o);
        }
        break;
    }
}

static inline BOOL IsMode2_0204695c(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void WirelessClientLink_HandleConnect(WirelessClientLink *o, UnkMsg_0204695c *m)
{
    u16 t;
    s32 a;
    s32 b;

    if (m->f8 != 6 || m->f2 != 1) {
        t = m->f2;
        if (o->wmError == 0) {
        switch (t) {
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
            if (IsMode2_0204695c()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple((u8 *)(u32)o->base.eventQueue, 0xf);
            o->wmError = t;
            break;
        }
        }
    }
    switch (m->f8) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        if (m->f2 == 0xb || m->f2 == 0xc || m->f2 == 1) {
            o->hasConnectFailed = 1;
            NetEventQueue_PushSimple((u8 *)(u32)o->base.eventQueue, 5);
        }
        break;
    case 7:
        if (m->f2 == 0xc) {
            o->hasConnectFailed = 1;
            NetEventQueue_PushSimple((u8 *)(u32)o->base.eventQueue, 5);
            break;
        }
        o->aid = m->fa;
        a = WM_GetMPReceiveBufferSize();
        b = WM_GetMPSendBufferSize();
        if (a >= 0x400) {
            OS_Terminate();
        }
        if (b >= 0x400) {
            OS_Terminate();
        }
        if (((s32 (*)(void *, u32, u16, u32, u16, s32))WM_StartMP)((void *)WirelessClientLink_OnMpEvent, (u32)o->recvBuffer, a, (u32)o->sendBuffer, b, 1) != 2) {
            o->hasConnectFailed = 1;
            NetEventQueue_PushSimple((u8 *)(u32)o->base.eventQueue, 5);
        }
        break;
    case 9:
        if (IsMode2_0204695c()) {
            NetErrorScreen_Show(0);
        }
        o->isDisconnected = 1;
        o->base.state = 8;
        NetSession_RemoveAllPlayers(o->base.session);
        break;
    case 0x1a:
        if (IsMode2_0204695c()) {
            NetErrorScreen_Show(0);
        }
        o->isDisconnected = 1;
        o->base.state = 8;
        NetSession_RemoveAllPlayers(o->base.session);
        break;
    }
}

#pragma thumb reset

/* w55: shared error-latch inline for UnkStruct_wlchild. */
/* w55: child-side wireless object (ctor WirelessClientLink_ctor), singleton gWirelessClientLink. */

#pragma thumb on

void WirelessClientLink_OnMpEvent(UnkMsg_02046b08 *m) {
    WirelessClientLink *p = gWirelessClientLink;
    LatchError(p, m->code);
    switch (m->type) {
    case 0xa:
        NetLink_CallMpStartCallback((s32)p, (s32)m);
        if (p->base.wfsShare) {
            WfsShare_StartChild((u8 *)(u32)p->base.wfsShare);
        }
        ((void (*)(u32, u8))NetSession_Join)((u32)p->base.session, p->aid);
        NetSession_AddPlayer((u8 *)(u32)p->base.session, 0);
        ((void (*)(s32, void (*)(void), s32))WM_SetPortCallback)(0xc, ((void (*)(void))WirelessClientLink_OnPortReceive), 0);
        ((void (*)(s32, void (*)(void), s32))WM_SetPortCallback)(4, ((void (*)(void))WirelessClientLink_OnPortReceive), 0);
        if (p->pendingSends == 0) {
            NetSession_SendUpdate((NetSession *)(u32)p->base.session, (UnkConn_02042434 *)p);
        }
        p->base.state = 4;
        break;
    case 0xb:
    case 0xc:
    case 0xd:
        break;
    }
}

void WirelessClientLink_OnPortReceive(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)&gWirelessClientLink);
    if (*(u16 *)((u8 *)p0 + 0x2) == 0) {
        if (*(u16 *)((u8 *)p0 + 0x4) == 0x15) {
            DC_InvalidateRange((void *)*(u32 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p0 + 0x10));
            ((s32 (*)(...))NetSession_ReceivePacket)(*(u32 *)((u8 *)t0 + 0x4), *(u32 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p0 + 0x10));
        }
    }
}

s32 WirelessClientLink_GetWmError(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x31a8);
}

#pragma thumb reset

/* w55: child-side wireless object (ctor WirelessClientLink_ctor), singleton gWirelessClientLink. */

#pragma thumb on

static inline BOOL MacEq(const u8 *a, const u8 *b) {
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3] && a[4] == b[4] && a[5] == b[5]) {
        return TRUE;
    }
    return FALSE;
}

void WirelessClientLink_AddHost(UnkStruct_wlchild *p, UnkInfo_02046c30 *info, u32 a) {
    u32 i;
    if (info->f44 == 0x008002d2) {
        u32 n = p->f3ef0;
        for (i = 0; i < 16; i++) {
            if (i == n || MacEq(&p->ptrs[i]->f8[4], info->mac)) {
                BOOL isNew = (i == n) ? TRUE : FALSE;
                UnkStruct_wlbss *e = p->ptrs[i];
                u32 en = OS_DisableInterrupts();
                if (isNew || *(u16 *)&e->f8[0x48] != info->f48) {
                    e->f4 = ++p->f3f00;
                }
                e->f0 = a;
                MIi_CpuCopyFast(info, e->f8, 0xc0);
                p->f322c = 1;
                if (isNew) {
                    p->f3ef0++;
                }
                OS_RestoreInterrupts(en);
                return;
            }
        }
    }
}

#pragma thumb reset

/* w55: shared error-latch inline for UnkStruct_wlchild. */
/* w55: child-side wireless object (ctor WirelessClientLink_ctor), singleton gWirelessClientLink. */

#pragma thumb on

static inline UnkBoot_02046d10 *GetBoot(void) {
    return (UnkBoot_02046d10 *)DSSHARED(0x02fffc40);
}

static inline u8 *GetParentBss(void) {
    return IsMultiBootChild() ? GetBoot()->bss : 0;
}

void WirelessClientLink_StartScan(WirelessClientLink *p) {
    WMScanExParam prm;
    UnkTmp_02046d10 tmp;
    u8 *bss;
    u32 r;
    prm.scanBuf = p->scanBuffer;
    prm.scanBufSize = 0x400;
    prm.channelList = WM_GetAllowedChannel();
    prm.maxChannelTime = WM_GetDispersionScanPeriod();
    MI_CpuFill8(prm.ssid, 0xff, 0x20);
    bss = GetParentBss();
    if (bss) {
        MI_CpuCopy8(bss + 4, prm.bssid, 6);
        MB_ReadMultiBootParentBssDesc((u8 *)&tmp, 0x160, 0x58, 0, 0);
        p->parentTgid = tmp.f48 + 1;
        p->isTgidFiltered = 1;
    } else {
        MI_CpuFill8(prm.bssid, 0xff, 6);
        p->isTgidFiltered = 0;
    }
    prm.scanType = 1;
    prm.ssidLength = 0;
    prm.ssidMatchLength = 0;
    p->isScanPending = 1;
    r = WM_StartScanEx((void *)WirelessClientLink_OnScan, &prm);
    if (r != 2) {
        p->isScanPending = 0;
        LatchError(p, r);
        p->base.state = 9;
    }
}

void WirelessClientLink_OnScan(s32 p0) {
    WirelessClientLink_HandleScan((WirelessClientLink *)*(u32 *)((u8 *)&gWirelessClientLink), (UnkMsg_020466b4 *)p0);
}

#pragma thumb reset

/* w55: shared error-latch inline for UnkStruct_wlchild. */
/* w55: child-side wireless object (ctor WirelessClientLink_ctor), singleton gWirelessClientLink. */

#pragma thumb on

BOOL WirelessClientLink_Transmit(WirelessClientLink *p, NetPacketHeader *m, u32 flag) {
    void *buf = (void *)NetPacketHeap_Alloc(((u8 *)&p->base.packetHeap), m->size);
    u32 r;
    MI_CpuCopy8(m, buf, m->size);
    if (!flag) {
        u32 en = OS_DisableInterrupts();
        p->pendingSends++;
        OS_RestoreInterrupts(en);
    }
    {
        u16 mask = m->destination;
        u16 size = m->size;
        r = WM_SetMPDataToPortEx((void *)WirelessClientLink_OnDataSent, 0, (u16 *)buf, size, mask, flag ? 0xc : 4, flag);
    }
    if (r != 2) {
        NetPacketHeap_Free(((u8 *)&p->base.packetHeap), (s32)buf);
        LatchError(p, r);
        {
            u32 en = OS_DisableInterrupts();
            p->pendingSends--;
            OS_RestoreInterrupts(en);
        }
        return FALSE;
    }
    return TRUE;
}

void WirelessClientLink_ForceError(WirelessClientLink *g) {
    if (g->wmError == 0) {
        if (check_mode2()) {
            NetErrorScreen_Show(0);
        }
        NetEventQueue_PushSimple((u8 *)(*(UnkStruct_wl_WirelessClientLink_ForceError *)&g->base).unkc, 0xf);
        g->wmError = 1;
    }
}

#pragma thumb reset

