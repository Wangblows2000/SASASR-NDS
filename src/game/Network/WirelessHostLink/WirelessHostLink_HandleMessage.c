#include <nitro/types.h>

typedef struct {
    u32 type : 8;
    u32 src : 4;
    u32 dst : 4;
    u32 size : 16;
} UnkHdr_020472b8;

typedef struct {
    u16 f0;
    u16 f2;
    UnkHdr_020472b8 hdr;
} UnkMsg_020472b8;

typedef struct {
    u8 pad0[8];
    u32 f8;
    u16 fc;
} UnkParam_020472b8;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 f3194[0x31a8 - 0x3194];
    u32 f31a8;
    u8 pad31ac[0x31b8 - 0x31ac];
    u32 f31b8;
    u8 pad31bc[0x31c8 - 0x31bc];
    u32 f31c8;
    UnkParam_020472b8 *f31cc;
    u8 f31d0;
    u8 f31d1;
    u8 f31d2;
    u8 f31d3;
    u8 f31d4;
    u8 pad31d5[3];
    u8 f31d8;
    u8 f31d9;
} UnkObj_020472b8;

void WirelessHostLink_StartWireless(UnkObj_020472b8 *o, BOOL a, u16 b);
s32 NetLink_GetState(UnkObj_020472b8 *o);
s32 WM_SetParentParameter(void *cb, UnkParam_020472b8 *p);
void NetLink_WaitCallback(UnkObj_020472b8 *o, s32 a);
s32 WM_StartParent(void *cb);
void NetEventQueue_PushSimple(u32 q, s32 v);
void WirelessHostLink_StopWireless(UnkObj_020472b8 *o);
s32 WM_SetEntry(void *cb, u8 a);
s32 WM_SetGameInfo(void *cb, u32 a, u32 b, u32 c, u16 d, u8 e);
BOOL NetSession_IsJoined(void *g);
UnkHdr_020472b8 *NetPacketHeap_Alloc(void *pool, u32 size);
void NetPacketHeap_Free(void *pool, UnkHdr_020472b8 *e);
u32 WM_GetConnectedAIDs(void);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 WM_SetMPDataToPortEx(void *cb, s32 a, void *b, u16 c, u32 d, s32 e, s32 f);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 s);
void WirelessHostLink_OnParentParameterSet(void);
void WirelessHostLink_OnParentEvent(void);
void WirelessHostLink_OnEntrySet(void);
void WirelessHostLink_OnGameInfoSet(void);
void WirelessHostLink_OnDataSent(void);

#pragma thumb on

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
            NetEventQueue_PushSimple((o)->fc, 0xf);   \
            (o)->f31a8 = (r);              \
            break;                         \
        }                                  \
    }

void WirelessHostLink_HandleMessage(UnkObj_020472b8 *o, UnkMsg_020472b8 *m)
{
    s32 r;
    s32 s;
    u32 len;
    UnkHdr_020472b8 *e;
    u32 h;

    if (o->f31d4 != 0) {
        return;
    }
    switch (m->f2) {
    case 0:
        WirelessHostLink_StartWireless(o, ((u8 *)m)[4] != 0 ? TRUE : FALSE, ((u8 *)m)[5]);
        break;
    case 1:
        if (NetLink_GetState(o) == 10) {
            o->f10 = 5;
            WM_SetParentParameter(WirelessHostLink_OnParentParameterSet, o->f31cc);
            NetLink_WaitCallback(o, 1);
            r = WM_StartParent(WirelessHostLink_OnParentEvent);
            if (r != 2) {
                SETERR_020472b8(o, r);
                o->f10 = 9;
                WirelessHostLink_StopWireless(o);
            }
        }
        break;
    case 2:
        WirelessHostLink_StopWireless(o);
        break;
    case 3:
        o->f31d3 = 0;
        if (WM_SetEntry(WirelessHostLink_OnEntrySet, *(volatile u8 *)&o->f31d3) == 2) {
            NetLink_WaitCallback(o, 1);
        }
        break;
    case 4:
        o->f31d3 = 1;
        if (WM_SetEntry(WirelessHostLink_OnEntrySet, *(volatile u8 *)&o->f31d3) == 2) {
            NetLink_WaitCallback(o, 1);
        }
        break;
    case 5:
        if (o->f31d2 != 0 && o->f31d1 == 0) {
            u8 fl = *(volatile u8 *)&o->f31d3;
            if (WM_SetGameInfo(WirelessHostLink_OnGameInfoSet, o->f31c8, 0x70, o->f31cc->f8, o->f31cc->fc, fl) == 2) {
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
        if (NetSession_IsJoined(o->f4)) {
            e = NetPacketHeap_Alloc(o->f3194, len + 4);
            e->type = 0x37;
            e->size = len + 4;
            e->src = 0;
            e->dst = WM_GetConnectedAIDs();
            MI_CpuCopy8(&m->hdr, e + 1, len);
            r = WM_SetMPDataToPortEx(WirelessHostLink_OnDataSent, 0, e, e->size, WM_GetConnectedAIDs(), 0xc, 1);
            if (r != 2) {
                NetPacketHeap_Free(o->f3194, e);
                SETERR_020472b8(o, r);
            }
        }
        break;
    case 8:
        if (NetSession_IsJoined(o->f4)) {
            e = NetPacketHeap_Alloc(o->f3194, m->hdr.size);
            MI_CpuCopy8(&m->hdr, e, m->hdr.size);
            s = OS_DisableInterrupts();
            o->f31b8++;
            OS_RestoreInterrupts(s);
            { h = *(u32 *)&m->hdr; r = WM_SetMPDataToPortEx(WirelessHostLink_OnDataSent, 0, e, (u16)(h >> 16), (u16)((h << 16) >> 28), 4, 0); }
            if (r != 2) {
                NetPacketHeap_Free(o->f3194, e);
                SETERR_020472b8(o, r);
                s = OS_DisableInterrupts();
                o->f31b8--;
                OS_RestoreInterrupts(s);
            }
        }
        break;
    case 9:
        if (NetSession_IsJoined(o->f4)) {
            e = NetPacketHeap_Alloc(o->f3194, m->hdr.size);
            MI_CpuCopy8(&m->hdr, e, m->hdr.size);
            { h = *(u32 *)&m->hdr; r = WM_SetMPDataToPortEx(WirelessHostLink_OnDataSent, 0, e, (u16)(h >> 16), (u16)((h << 16) >> 28), 0xc, 1); }
            if (r != 2) {
                NetPacketHeap_Free(o->f3194, e);
                SETERR_020472b8(o, r);
            }
        }
        break;
    }
}

#pragma thumb reset
