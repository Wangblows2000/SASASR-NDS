#include <nitro/types.h>
#include "game/Network/NetSession.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/MultibootParent.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetInfoRequests.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetPacketQueue.h"
#include "game/Network/WfcLink.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct Pkt1_02041920 Pkt1_02041920;
typedef struct UnkMsg_02041e74 UnkMsg_02041e74;
typedef struct UnkStruct_02042138_sub UnkStruct_02042138_sub;
typedef struct UnkStruct_020421b8_sub UnkStruct_020421b8_sub;
typedef struct UnkStruct_020431f4_NetManager_SendPacket UnkStruct_020431f4_NetManager_SendPacket;

struct UnkStruct_020421b8_sub {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
};

struct Pkt1_02041920 {
    NetPacketHeader hdr;
    u8 data[0x18];
};

struct UnkStruct_02042138_sub {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
};

struct UnkMsg_02041e74 {
    u32 type : 8;
    u32 ch : 4;
    u32 mask : 4;
    u32 kind : 16;
    u32 val;
};

#pragma thumb on

NetSession *NetSession_ctor(NetSession *o, void *heap, u32 b)
{
    u32 i;
    u32 j;
    NetPlayerSlot *s;

    o->heap = heap;
    o->playerMask = 0;
    o->isJoined = 0;
    o->localPlayer = 0;
    o->wfcGroupId = 0;
    o->events = (NetEventQueue *)b;
    o->dataTarget = 0;
    o->localState = 0;
    o->isStateChanged = 0;
    o->stateSentMask = 0;
    o->areStatesEqual = 1;
    o->startTime = 0;
    o->timedMessageTime = 0;
    o->timedMessageValue = 0;
    o->timedMessageSender = 0;
    o->unk_418 = 0;
    o->dataDelay = 0;
    for (j = 0; j < 4; j++) {
        o->friendKeys.keys[j] = 0;
    }
    o->friendKeys.pendingMask = 0;
    o->friendKeys.receivedMask = 0;
    o->friendKeys.roster = 0;
    o->leader = 0;
    for (i = 0; i < 4; i++) {
        o->slots[i] = (NetPlayerSlot *)NetHeap_Alloc((u8 *)o->heap, 0xc2, (u16)(i + 0x28));
        s = o->slots[i];
        for (j = 0; j < 3; j++) {
            MI_CpuFill8(s->data[j], 0, 0x40);
        }
        s->current = 0;
        s->isActive = 0;
        o->unk_41c[i] = 0;
        o->unk_42c[i] = 0;
        o->friendIds[0] = 0;
    }
    MIi_CpuClear16(0, ((u8 *)&o->localName), 0x18);
    MI_CpuFill8(((u8 *)&o->names), 0, 0x60);
    MI_CpuFill8(((u8 *)&o->states), 0, 0x10);
    MI_CpuFill8(o->initialData, 0, 0x40);
    o->packetBuffer = (void *)NetHeap_Alloc((u8 *)o->heap, 0x2200, 0x3f);
    NetPacketQueue_Init((NetPacketQueue *)((u8 *)&o->packets), (u32)o->packetBuffer, 0x2000, 0x200, 1);
    MI_CpuFill8(((u8 *)&o->playerDataCallbacks), 0, 0x20);
    MI_CpuFill8(((u8 *)&o->messageCallback), 0, 8);
    MI_CpuFill8(((u8 *)&o->stateCallback), 0, 8);
    o->pingTarget = 0;
    o->pingDelay = 0;
    MI_CpuFill8(((u8 *)&o->pingNumbers), 0, 0x10);
    MI_CpuFill8(((u8 *)&o->clockOffset), 0, 0x140);
    MI_CpuFill8(((u8 *)&o->roundTrip), 0, 0x140);
    o->requests = (NetInfoRequests *)NetHeap_Alloc((u8 *)o->heap, 0x1c, 0x40);
    NetInfoRequests_ctor((u8 *)o->requests);
    return o;
}

void NetSession_SetLocalNameFromChars(u8 *o, const u8 *s)
{
    u16 buf[12] = {0};
    u8 i;
    for (i = 0; i < 11; i++) {
        buf[i] = s[i];
    }
    MIi_CpuCopy16(buf, o + 0x58, 0x18);
    *(u16 *)(o + 0x6e) = 0;
}

void NetSession_SetLocalName(s32 p0, s32 p1) {
    MIi_CpuCopy16((const void *)p1, ((u8 *)p0 + 0x58), 0x18);
    *(u16 *)((u8 *)p0 + 0x6e) = 0;
}

s32 NetSession_GetLocalName(s32 p0) {
    return (s32)((u8 *)p0 + 0x58);
}

s32 NetSession_GetPlayerName(s32 p0, s32 p1) {
    return ((s32)((u8 *)p0 + 0x70) + ((s32)p1 * 0x18));
}

void NetSession_SetLocalFriendData(s32 p0, s32 p1) {
    MI_CpuCopy8((const void *)p1, ((u8 *)p0 + 0x3fc), 0xc);
}

static inline void clr(NetPlayerSlot *p)
{
    u32 j;
    for (j = 0; j < 3; j++) {
        if (j != 2) {
            MI_CpuFill8(p->data[j], 0, 0x40);
        }
    }
    p->current = 0;
    p->isActive = 0;
}

void NetSession_Reset(u8 *o)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        clr(((NetPlayerSlot **)(o + 8))[i]);
    }
    o[0xd5] = 0;
    for (i = 0; i < 4; i++) {
        *(u32 *)(o + 0x100 + i * 4) = 0;
    }
    MI_CpuFill8(o + 0x70, 0, 0x60);
    MI_CpuFill8(o + 0x158, 0, 0x140);
    MI_CpuFill8(o + 0x298, 0, 0x140);
    o[0xd4] = 0;
    if (*(u32 *)(o + 0xd0) != 0) {
        *(u32 *)(o + 0xd0) = 0;
    }
    *(u32 *)(o + 0x464) = 0;
    *(u32 *)(o + 0x460) = 0;
    o[0x46c] = 0;
}

void NetSession_Update(u8 *o)
{
    NetPlayerSlot *p;
    NetSession_ProcessPackets((Grp_02041920 *)o);
    p = ((NetPlayerSlot **)(o + 8))[o[0xd5]];
    if (o[0xd4] != 0) {
        MI_CpuCopy8(p->data[2], p->data[1 - p->current], 0x40);
        p->current = 1 - p->current;
    }
    NetSession_SendState((NetSession *)o);
    NetInfoRequests_Update((NetInfoRequests *)*(u32 *)(o + 0x3f8));
}

static inline BOOL IsActive_02041920(NetPlayerSlot *p, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return p->isActive;
}

static inline BOOL IsMember_02041920(Grp_02041920 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return o->tab[idx]->isActive;
}

static inline void Leave_02041920(Grp_02041920 *o, u8 idx)
{
    NetPlayerSlot *p = o->tab[idx];
    u8 *m;
    if (IsActive_02041920(p, idx)) {
        p->isActive = 0;
        o->members &= ~(1 << idx);
        if (idx == o->ch) {
            o->active = 0;
            o->ch = 0;
            m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(o->q, 10, 0);
        } else {
            m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(o->q, 11, 1);
            m[0xc] = idx;
        }
        NetEventQueue_Push((u8 *)o->q, m);
        NetInfoRequests_ClearPlayer((u32 *)o->f3f8, idx);
    }
}

static inline void Clr_02041920(NetPlayerSlot *p)
{
    u32 j;
    for (j = 0; j < 3; j++) {
        if (j != 2) {
            MI_CpuFill8(p->data[j], 0, 0x40);
        }
    }
    p->current = 0;
    p->isActive = 0;
}

static inline void Join_02041920(Grp_02041920 *o, u8 idx)
{
    NetPlayerSlot *p = o->tab[idx];
    u8 *m;
    Clr_02041920(p);
    p->isActive = 1;
    o->members |= 1 << idx;
    MIi_CpuClear16(0, o->e70[idx], 0x18);
    m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(o->q, 7, 1);
    m[0xc] = idx;
    NetEventQueue_Push((u8 *)o->q, m);
    NetInfoRequests_Add((u32 *)o->f3f8, idx, 1);
    if (NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c)) == 1 || NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c)) == 2) {
        if (((s32 (*)(void *))DWC_IsValidFriendData)(o->f3fc)) {
            NetInfoRequests_Add((u32 *)o->f3f8, idx, 2);
        }
    }
}

static inline void Stat_02041920_upd(NetSampleStats *s)
{
    if (s->count < 16)
        s->average = s->sum / ++s->count;
    else
        s->average = s->sum / 16;
}

#define MIN_(a, b) ((a) <= (b) ? (a) : (b))

void NetSession_ProcessPackets(Grp_02041920 *o)
{
    Pkt1_02041920 pkt1;
    NetPacketFriendData pkt2;
    u8 buf[0xc];
    u32 flags;
    NetPacketPong *msg;

    if (o->active == 0) {
        ((void (*)(void *))NetPacketQueue_Clear)(o->queue);
        return;
    }
    while ((msg = ((NetPacketPong * (*)(void *))NetPacketQueue_Peek)(o->queue)) != NULL) {
        switch (msg->header.type) {
        case 0x38: {
            u32 size = msg->header.size - 4;
            NetPlayerSlot *p = o->tab[msg->header.sender];
            Cb_02041920 *cb;
            MI_CpuCopy8(&msg->number, p->data[1 - p->current], MIN_(size, 0x40));
            MI_CpuCopy8(&msg->number, p->data[2], MIN_(size, 0x40));
            p->current = 1 - p->current;
            cb = &o->cbs[msg->header.sender];
            if (cb->fn != NULL)
                cb->fn(cb->obj, msg);
            break;
        }
        case 0x39: {
            u32 i;
            for (i = 0; i < 4; i++) {
                if (i == o->ch)
                    continue;
                if (IsMember_02041920(o, i)) {
                    if (!(*(u16 *)&msg->number & (1 << i)))
                        Leave_02041920(o, i);
                } else {
                    if (*(u16 *)&msg->number & (1 << i))
                        Join_02041920(o, i);
                }
            }
            break;
        }
        case 0x37:
            if (o->cb130.fn != NULL)
                o->cb130.fn(o->cb130.obj, msg);
            break;
        case 0x3b: {
            u32 aid = msg->header.sender;
            if (msg->number == o->seq[aid]) {
                u32 now = *(vu32 *)DSSHARED(0x02fffc3c); s32 rtt = now - msg->sendTime;
                s32 ofs = msg->receiveTime - ((rtt + 1) >> 1) - msg->sendTime;
                NetSampleStats *s1 = &o->st1[aid];
                NetSampleStats *s2 = &o->st2[aid];
                s1->sum -= s1->history[s1->index];
                s2->sum -= s2->history[s2->index];
                s1->history[s1->index] = ofs;
                s2->history[s2->index] = rtt;
                s1->sum += ofs;
                s2->sum += rtt;
                if (++s1->index == 16)
                    s1->index = 0;
                if (++s2->index == 16)
                    s2->index = 0;
                Stat_02041920_upd(s1);
                Stat_02041920_upd(s2);
            }
            break;
        }
        case 0x3c:
            o->arr3d8[msg->header.sender] = msg->number;
            ((void (*)(Grp_02041920 *))NetSession_UpdateStatesEqual)(o);
            if (o->cb138.fn != NULL)
                o->cb138.fn(o->cb138.obj, msg);
            break;
        case 0x3d:
            if (NetInfoRequests_Has(o->f3f8, msg->header.sender, 1)) {
                u16 *s;
                NetInfoRequests_Remove((u32 *)o->f3f8, msg->header.sender, 1);
                MIi_CpuCopy16(&msg->number, o->e70[msg->header.sender], 0x18);
                s = (u16 *)&msg->number;
                while (*s != 0)
                    s++;
            }
            break;
        case 0x3e:
            if (NetInfoRequests_Has(o->f3f8, msg->header.sender, 2)) {
                u32 q;
                NetInfoRequests_Remove((u32 *)o->f3f8, msg->header.sender, 2);
                q = o->q;
                MI_CpuCopy8(&msg->number, buf, 0xc);
                if (((s32 (*)(void *))DWC_IsValidFriendData)(buf)) {
                    u8 *m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(q, 8, 0xd);
                    m[0xc] = msg->header.sender;
                    MI_CpuCopy8(&msg->number, m + 0xd, 0xc);
                    NetEventQueue_Push((u8 *)q, m);
                }
            }
            break;
        case 0x3f:
            flags = msg->number;
            if (flags & 1) {
                flags &= ~1;
                pkt1.hdr.type = 0x3d;
                pkt1.hdr.size = 0x1c;
                pkt1.hdr.sender = o->ch;
                pkt1.hdr.destination = 1 << msg->header.sender;
                MIi_CpuCopy16(o->f58, pkt1.data, 0x18);
                NetManager_SendPacket((UnkStruct_020431f4_NetManager_SendPacket *)(*(u32 *)data_027e018c), (s32)&pkt1, 0, 0x28);
            }
            if (flags & 2) {
                flags &= ~2;
                pkt2.header.type = 0x3e;
                pkt2.header.size = 0x10;
                pkt2.header.sender = o->ch;
                pkt2.header.destination = 1 << msg->header.sender;
                MI_CpuCopy8(o->f3fc, pkt2.friendData, 0xc);
                NetManager_SendPacket((UnkStruct_020431f4_NetManager_SendPacket *)(*(u32 *)data_027e018c), (s32)&pkt2, 0, 0x28);
            }
            if (flags != 0) {
                u8 *m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(o->q, 9, 5);
                m[0xc] = msg->header.sender;
                MI_CpuCopy8(&flags, m + 0xd, 4);
                NetEventQueue_Push((u8 *)o->q, m);
            }
            break;
        }
        ((void (*)(void *))NetPacketQueue_Pop)(o->queue);
    }
}

void NetSession_SendState(NetSession *p) {
    u32 o = p->stateSentMask;
    u32 m = p->playerMask & ~(1 << p->localPlayer);
    u8 ch;
    o &= m;
    p->stateSentMask = o;
    ch = p->localPlayer;
    if (p->isStateChanged) {
        UnkMsg_02041e74 a;
        p->isStateChanged = 0;
        a.type = 0x3c;
        a.kind = 8;
        a.ch = ch;
        a.mask = m;
        if (a.mask) {
            a.val = p->localState;
            NetManager_SendPacket((*(void * *)data_027e018c), (s32)&a, 1, -1);
            p->stateSentMask = a.mask;
        }
    } else {
        m &= ~p->stateSentMask;
        if (m) {
            UnkMsg_02041e74 b;
            b.type = 0x3c;
            b.kind = 8;
            b.ch = ch;
            b.mask = m;
            if (b.mask) {
                b.val = p->localState;
                NetManager_SendPacket((*(void * *)data_027e018c), (s32)&b, 1, -1);
                p->stateSentMask |= b.mask;
            }
        }
    }
}

s32 NetSession_GetPlayerData(s32 p0, s32 p1) {
    return (*(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x8) + 0x80);
}

s32 NetSession_IsJoined(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0xd4);
}

s32 NetSession_IsPlayerActive(s32 p0, s32 p1) {
    if ((u32)(s32)p1 >= (u32)4) {
        return 0;
    }
    return *(u8 *)(*(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x8) + 0xc1);
}

s32 NetSession_GetPlayerFriendId(s32 p0, s32 p1) {
    if ((u32)(s32)p1 >= (u32)4) {
        return 0;
    }
    return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x100);
}

s32 NetSession_GetLocalPlayer(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0xd5);
}

s32 NetSession_GetPlayerMask(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0xd0);
}

u32 NetSession_GetRemotePlayerMask(u8 *p)
{
    return *(u32 *)(p + 0xd0) & ~(1 << p[0xd5]);
}

void NetSession_AddPlayer(u8 *o, u32 idx)
{
    NetPlayerSlot *p = ((NetPlayerSlot **)(o + 8))[idx];
    u8 *m;
    clr(p);
    p->isActive = 1;
    *(u32 *)(o + 0xd0) |= 1 << idx;
    MIi_CpuClear16(0, o + 0x70 + idx * 0x18, 0x18);
    m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(*(u32 *)(o + 4), 7, 1);
    m[0xc] = idx;
    NetEventQueue_Push((u8 *)*(u32 *)(o + 4), m);
    NetInfoRequests_Add((u32 *)*(u32 *)(o + 0x3f8), idx, 1);
    if (NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c)) == 1 || NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c)) == 2) {
        if (((s32 (*)(void *))DWC_IsValidFriendData)(o + 0x3fc)) {
            NetInfoRequests_Add((u32 *)*(u32 *)(o + 0x3f8), idx, 2);
        }
    }
}

#pragma thumb reset

/* w55: group/session object (members bitmask at 0xd0, current channel at 0xd5). */

#pragma thumb on

void NetSession_Join(UnkStruct_netgrp *p, u32 ch) {
    NetPlayerSlot *obj = p->tab[ch];
    u32 i;
    u8 *m;
    for (i = 0; i < 3; i++) {
        if (i != 2) {
            MI_CpuFill8(obj->data[i], 0, 0x40);
        }
    }
    obj->current = 0;
    obj->isActive = 0;
    obj->isActive = 1;
    p->active = 1;
    p->ch = ch;
    p->members |= 1 << ch;
    MIi_CpuCopy16(p->f58, p->e70[ch], 0x18);
    MI_CpuCopy8(p->f18, p->tab[ch]->data[2], 0x40);
    p->arr3d8[p->ch] = p->f3e8;
    p->f3ec = 1;
    p->f3f0 = 0;
    m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(p->q, 6, 1);
    m[0xc] = ch;
    NetEventQueue_Push((u8 *)p->q, m);
    NetInfoRequests_ClearPlayer((u32 *)p->f3f8, ch);
}

static inline BOOL isActive(UnkStruct_02042138_sub *p, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return p->c1;
}

void NetSession_RemovePlayer(u8 *o, u32 idx)
{
    UnkStruct_02042138_sub *p = ((UnkStruct_02042138_sub **)(o + 8))[idx];
    u8 *m;
    if (isActive(p, idx)) {
        p->c1 = 0;
        *(u32 *)(o + 0xd0) &= ~(1 << idx);
        if (idx == o[0xd5]) {
            o[0xd4] = 0;
            o[0xd5] = 0;
            m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(*(u32 *)(o + 4), 10, 0);
        } else {
            m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(*(u32 *)(o + 4), 11, 1);
            m[0xc] = idx;
        }
        NetEventQueue_Push((u8 *)*(u32 *)(o + 4), m);
        NetInfoRequests_ClearPlayer((u32 *)*(u32 *)(o + 0x3f8), idx);
    }
}

static inline BOOL isActive_NetSession_Leave(UnkStruct_020421b8_sub *p, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return p->c1;
}

static inline void deact(u8 *o, u32 idx)
{
    UnkStruct_020421b8_sub *p = ((UnkStruct_020421b8_sub **)(o + 8))[idx];
    u8 *m;
    if (isActive_NetSession_Leave(p, idx)) {
        p->c1 = 0;
        *(u32 *)(o + 0xd0) &= ~(1 << idx);
        if (idx == o[0xd5]) {
            o[0xd4] = 0;
            o[0xd5] = 0;
            m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(*(u32 *)(o + 4), 10, 0);
        } else {
            m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(*(u32 *)(o + 4), 11, 1);
            m[0xc] = idx;
        }
        NetEventQueue_Push((u8 *)*(u32 *)(o + 4), m);
        NetInfoRequests_ClearPlayer((u32 *)*(u32 *)(o + 0x3f8), idx);
    }
}

void NetSession_Leave(u8 *o)
{
    if (o[0xd4] != 0) {
        deact(o, o[0xd5]);
    }
}

#pragma thumb reset

/* w55: group/session object (members bitmask at 0xd0, current channel at 0xd5). */

#pragma thumb on

static inline BOOL IsActive(NetSession *p, u32 i) {
    if (i >= 4) {
        return FALSE;
    }
    return p->slots[i]->isActive;
}

static inline void Remove(NetSession *p, u8 i) {
    NetPlayerSlot *obj = p->slots[i];
    u8 *m;
    if (!(i >= 4 ? 0 : obj->isActive)) {
        return;
    }
    obj->isActive = 0;
    p->playerMask &= ~(1 << i);
    if (i == p->localPlayer) {
        p->isJoined = 0;
        p->localPlayer = 0;
        m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)((u32)p->events, 10, 0);
    } else {
        m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)((u32)p->events, 11, 1);
        m[0xc] = i;
    }
    NetEventQueue_Push((u8 *)(u32)p->events, m);
    NetInfoRequests_ClearPlayer((u32 *)(u32)p->requests, i);
}

void NetSession_RemoveAllPlayers(NetSession *p) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (i != p->localPlayer && IsActive(p, i)) {
            Remove(p, i);
        }
    }
    if (p->isJoined) {
        Remove(p, p->localPlayer);
    }
}

void NetSession_ReceivePacket(u8 *o, const void *m)
{
    NetPacketPing in;
    NetPacketPong out;
    NetPacketHeader hdr;
    MI_CpuCopy8(m, &hdr, 4);
    switch (hdr.type) {
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x3f:
        NetPacketQueue_Push((NetPacketQueue *)(o + 0xdc), m);
        return;
    case 0x3a:
        MI_CpuCopy8(m, &in, 12);
        out.header.type = 0x3b;
        out.header.size = 0x10;
        out.header.sender = o[0xd5];
        out.header.destination = 1 << in.header.sender;
        out.number = in.number;
        out.sendTime = in.sendTime;
        out.receiveTime = *(vu32 *)DSSHARED(0x02fffc3c);
        NetManager_SendPacket((UnkStruct_020431f4_NetManager_SendPacket *)(*(u32 *)data_027e018c), (s32)&out, 0, 5);
        break;
    }
}

#pragma thumb reset

