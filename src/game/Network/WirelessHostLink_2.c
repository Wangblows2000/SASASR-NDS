#include <nitro/types.h>
#include "game/Network/WirelessHostLink.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetSession.h"
#include "game/Network/WfcLink.h"
#include "game/Network/WfsShare.h"
#include "game/Network/WirelessClientLink.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroSDK/wm/wm_system.h"

typedef struct UnkConn_02042434 UnkConn_02042434;

/* w55: kind-1 wireless object (ctor WirelessHostLink_ctor), singleton gWirelessHostLink. */

static inline void LatchHostError(WirelessClientLink *p, u32 code) {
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

void WirelessHostLink_OnMpEvent(UnkMsg_020482cc *m) {
    WirelessClientLink *p = (WirelessClientLink *)gWirelessHostLink;
    LatchHostError(p, m->code);
    switch (m->type) {
    case 0xa:
        NetLink_CallMpStartCallback((s32)p, (s32)m);
        if (p->base.wfsShare) {
            WfsShare_StartParent((u8 *)(u32)p->base.wfsShare);
        }
        ((void (*)(u32, u8))NetSession_Join)((u32)p->base.session, WM_GetAID());
        ((void (*)(s32, void (*)(void), s32))WM_SetPortCallback)(0xc, ((void (*)(void))WirelessHostLink_OnPortReceive), 0);
        ((void (*)(s32, void (*)(void), s32))WM_SetPortCallback)(4, ((void (*)(void))WirelessHostLink_OnPortReceive), 0);
        if (p->sendBuffer == 0) {
            NetSession_SendUpdate((NetSession *)(u32)p->base.session, (UnkConn_02042434 *)p);
        }
        break;
    case 0xb:
    case 0xc:
    case 0xd:
        break;
    }
}

void WirelessHostLink_OnPortReceive(s32 p0) {
    WirelessHostLink_HandlePortReceive((UnkStruct_wlhost *)*(u32 *)((u8 *)&gWirelessHostLink), (UnkEvent_020483ac *)p0);
}

#pragma thumb reset

/* w55: kind-1 wireless object (ctor WirelessHostLink_ctor), singleton gWirelessHostLink. */

static inline void LatchHostError_WirelessHostLink_HandlePortReceive(UnkStruct_wlhost *p, u32 code) {
    if (p->f31a8 == 0) {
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
            NetEventQueue_PushSimple((u8 *)p->fc, 0xf);
            p->f31a8 = code;
            break;
        }
    }
}

#pragma thumb on

void WirelessHostLink_HandlePortReceive(UnkStruct_wlhost *p, UnkEvent_020483ac *ev) {
    if (ev->err == 0 && ev->type == 0x15) {
        NetPacketHeader *m;
        DC_InvalidateRange(ev->data, ev->size);
        m = ev->data;
        if (m->destination != 1) {
            u16 dst = m->destination & ~1 & ~(1 << ev->aid);
            if (dst) {
                void *buf = (void *)NetPacketHeap_Alloc(p->sub, ev->size);
                u32 r;
                MI_CpuCopy8(ev->data, buf, ev->size);
                if (ev->port == 4) {
                    u32 en = OS_DisableInterrupts();
                    p->f31b8++;
                    OS_RestoreInterrupts(en);
                }
                r = WM_SetMPDataToPortEx(WirelessHostLink_OnDataSent, 0, buf, ev->size, dst, ev->port, 0);
                if (r != 2) {
                    NetPacketHeap_Free(p->sub, (s32)buf);
                    LatchHostError_WirelessHostLink_HandlePortReceive(p, r);
                    if (ev->port == 4) {
                        u32 en = OS_DisableInterrupts();
                        p->f31b8--;
                        OS_RestoreInterrupts(en);
                    }
                }
            }
        }
        if (m->destination & 1) {
            ((void (*)(u32, NetPacketHeader *, u32))NetSession_ReceivePacket)(p->h, ev->data, ev->size);
        }
    }
}

s32 WirelessHostLink_GetWmError(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x31a8);
}

#pragma thumb reset

/* w55: kind-1 wireless object (ctor WirelessHostLink_ctor), singleton gWirelessHostLink. */

static inline void LatchHostError_WirelessHostLink_Transmit(UnkStruct_wlhost *p, u32 code) {
    if (p->f31a8 == 0) {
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
            NetEventQueue_PushSimple((u8 *)p->fc, 0xf);
            p->f31a8 = code;
            break;
        }
    }
}

#pragma thumb on

BOOL WirelessHostLink_Transmit(UnkStruct_wlhost *p, NetPacketHeader *m, u32 flag) {
    void *buf = (void *)NetPacketHeap_Alloc(p->sub, m->size);
    u32 r;
    if (buf == 0) {
        return FALSE;
    }
    MI_CpuCopy8(m, buf, m->size);
    if (!flag) {
        u32 en = OS_DisableInterrupts();
        p->f31b8++;
        OS_RestoreInterrupts(en);
    }
    {
        u16 mask = m->destination;
        u16 size = m->size;
        r = WM_SetMPDataToPortEx(WirelessHostLink_OnDataSent, 0, buf, size, mask, flag ? 0xc : 4, flag);
    }
    if (r != 2) {
        NetPacketHeap_Free(p->sub, (s32)buf);
        LatchHostError_WirelessHostLink_Transmit(p, r);
        {
            u32 en = OS_DisableInterrupts();
            p->f31b8--;
            OS_RestoreInterrupts(en);
        }
        return FALSE;
    }
    return TRUE;
}

void WirelessHostLink_ForceError(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x31a8) == 0) {
        NetEventQueue_PushSimple((u8 *)*(u32 *)((u8 *)p0 + 0xc), 0xf);
        *(u32 *)((u8 *)p0 + 0x31a8) = 1;
    }
}

#pragma thumb reset

