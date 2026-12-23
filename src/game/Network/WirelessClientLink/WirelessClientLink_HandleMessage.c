#include <nitro/types.h>

typedef struct {
    u32 type : 8;
    u32 a : 4;
    u32 b : 4;
    u32 size : 16;
} UnkHdr_02045798;

typedef struct {
    UnkHdr_02045798 hdr;
    u8 data[1];
} UnkPkt_02045798;

typedef struct {
    u16 len;
    u16 type;
    UnkPkt_02045798 pkt;
} UnkEvt_02045798;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 heap[0x31a8 - 0x3194];
    u32 f31a8;
    u8 pad31ac[0x322c - 0x31ac];
    u8 f322c;
    u8 pad322d[3];
    u8 buf[16][0xc8];
    u8 *bufp[16];
    u32 f3ef0;
    u8 pad3ef4[0x3f04 - 0x3ef4];
    u32 f3f04;
    s32 f3f08;
    u8 pad3f0c[0x3f12 - 0x3f0c];
    u8 f3f12;
    u8 f3f13;
    u8 f3f14;
    u8 pad3f15[3];
    u8 f3f18;
} UnkObj_02045798;

BOOL WirelessClientLink_InitWm(UnkObj_02045798 *o);
u16 WM_GetAllowedChannel(void);
void OS_Terminate(void);
void WirelessClientLink_StopWireless(UnkObj_02045798 *o, s32 wait);
void MIi_CpuClearFast(u32 v, void *dst, u32 size);
void WirelessClientLink_StartScan(UnkObj_02045798 *o);
void WirelessClientLink_ConnectToHost(UnkObj_02045798 *o, u32 a);
s32 WM_Disconnect(void (*cb)(void), s32 a);
void WirelessClientLink_OnDisconnectDone(void);
void WirelessClientLink_OnDataSent(void);
void NetErrorScreen_Show(s32 a);
void NetEventQueue_PushSimple(u32 q, s32 v);
void NetLink_WaitCallback(UnkObj_02045798 *o, s32 a);
void NetSession_Leave(void *p);
BOOL NetSession_IsJoined(void *p);
UnkPkt_02045798 *NetPacketHeap_Alloc(void *heap, u32 size);
void NetPacketHeap_Free(void *heap, void *ptr);
s32 NetSession_GetRemotePlayerMask(void *p);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u16 WM_GetConnectedAIDs(void);
s32 WM_SetMPDataToPortEx(void (*cb)(void), s32 a, void *buf, u16 size, u16 mask, u16 port, u16 flag);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

#pragma thumb on
static inline BOOL IsMode2_02045798(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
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
    WirelessClientLink_StartScan(o);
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
        NetEventQueue_PushSimple(o->fc, 0xf);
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
        if (!WirelessClientLink_InitWm(o)) {
            break;
        }
        st = WM_GetAllowedChannel();
        if (st == 0x8000) {
            OS_Terminate();
        }
        if (st == 0) {
            o->f10 = 9;
            WirelessClientLink_StopWireless(o, 1);
            return;
        }
        Reset_02045798(o);
        return;
    case 1:
        WirelessClientLink_StopWireless(o, 1);
        return;
    case 2:
        Reset_02045798(o);
        return;
    case 3:
        WirelessClientLink_ConnectToHost(o, *(u32 *)&e->pkt);
        return;
    case 4:
        o->f10 = 8;
        r = WM_Disconnect(WirelessClientLink_OnDisconnectDone, 0);
        if (r != 2) {
            if (o->f31a8 == 0) {
                Error_02045798(o, r);
            }
            WirelessClientLink_StopWireless(o, 1);
        } else {
            NetLink_WaitCallback(o, 1);
            Reset_02045798(o);
        }
        NetSession_Leave(o->f4);
        return;
    case 5:
        len = e->len;
        if (!NetSession_IsJoined(o->f4)) {
            return;
        }
        p = NetPacketHeap_Alloc(o->heap, len + 4);
        p->hdr.type = 0x37;
        p->hdr.size = len + 4;
        p->hdr.a = o->f3f04;
        p->hdr.b = NetSession_GetRemotePlayerMask(o->f4);
        MI_CpuCopy8(&e->pkt, p->data, len);
        r = WM_SetMPDataToPortEx(WirelessClientLink_OnDataSent, 0, p, p->hdr.size, WM_GetConnectedAIDs(), 0xc, 1);
        if (r == 2) {
            return;
        }
        NetPacketHeap_Free(o->heap, p);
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
                NetEventQueue_PushSimple(o->fc, 0xf);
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
        if (!NetSession_IsJoined(o->f4)) {
            return;
        }
        p = NetPacketHeap_Alloc(o->heap, e->pkt.hdr.size);
        MI_CpuCopy8(&e->pkt, p, e->pkt.hdr.size);
        ie = OS_DisableInterrupts();
        o->f3f08++;
        OS_RestoreInterrupts(ie);
        r = WM_SetMPDataToPortEx(WirelessClientLink_OnDataSent, 0, p, e->pkt.hdr.size, WM_GetConnectedAIDs(), 4, 0);
        if (r == 2) {
            return;
        }
        NetPacketHeap_Free(o->heap, p);
        if (o->f31a8 == 0) {
            Error_02045798(o, r);
        }
        ie = OS_DisableInterrupts();
        o->f3f08--;
        OS_RestoreInterrupts(ie);
        return;
    case 8:
        if (!NetSession_IsJoined(o->f4)) {
            return;
        }
        p = NetPacketHeap_Alloc(o->heap, e->pkt.hdr.size);
        MI_CpuCopy8(&e->pkt, p, e->pkt.hdr.size);
        r = WM_SetMPDataToPortEx(WirelessClientLink_OnDataSent, 0, p, e->pkt.hdr.size, WM_GetConnectedAIDs(), 0xc, 1);
        if (r == 2) {
            return;
        }
        NetPacketHeap_Free(o->heap, p);
        if (o->f31a8 == 0) {
            Error_02045798(o, r);
        }
        return;
    }
}
#pragma thumb reset
