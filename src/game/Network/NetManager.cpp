// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/NetManager.h"
#include "engine/Memory/Heap.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/MultibootParent.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetSession.h"
#include "game/Network/RequestLimiter.h"
#include "game/Network/WfcLink.h"
#include "game/Network/WfsShare.h"
#include "game/Network/WirelessClientLink.h"
#include "game/Network/WirelessHostLink.h"
#include "libs/DWC/base/dwc_init.h"
#include "libs/DWC/util/util_main.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef void (*UnkCb_02043124)(void *, void *);

extern "C" void *_Znwm(u32 size);

#pragma thumb on

NetManager *NetManager_ctor(NetManager *o)
{
    void *p;
    o->events.head = 0;
    o->events.tail = 0;
    (*(NetManager * *)data_027e018c) = o;
    o->wereWfcSettingsErased = 0;
    o->isDwcInitialised = 0;
    o->clientLink = 0;
    o->link = 0;
    o->hostLink = 0;
    o->wfcLink = 0;
    o->multibootParent = 0;
    o->wfsShare = 0;
    Heap_Push(0);
    p = _Znwm(8);
    if (p != NULL) {
        p = (void *)NetHeap_ctor((u8 *)p, 0x4c000);
    }
    o->heap = (NetHeap *)p;
    NetEventQueue_SetHeap((u8 *)&o->events.head, (s32)p);
    p = _Znwm(0x470);
    if (p != NULL) {
        p = NetSession_ctor((NetSession *)p, o->heap, (u32)&o->events.head);
    }
    o->session = (NetSession *)p;
    p = _Znwm(0x2c);
    if (p != NULL) {
        p = RequestLimiter_ctor((RequestLimiter *)p);
    }
    o->requestLimiter = (RequestLimiter *)p;
    Heap_Pop();
    return o;
}

static inline void Try(NetManager *p) {
    if (!p->isDwcInitialised) {
        if (((s32 (*)(void *, u32, void (*)(void), void (*)(void)))DWC_InitForProduction)(&data_02108134, 0x43533350, ((void (*)(void))NetManager_DwcAlloc), ((void (*)(void))NetManager_DwcFree)) == 3) {
            p->wereWfcSettingsErased = 1;
        }
        p->isDwcInitialised = 1;
    }
}

u8 NetManager_EnsureDwcInit(NetManager *p) {
    Try(p);
    if (!p->isDwcInitialised) {
        Try(p);
        if (!p->isDwcInitialised) {
            Try(p);
            if (!p->isDwcInitialised) {
                Try(p);
                NetManager_InitDwc((s32)p);
            }
        }
    }
    return p->wereWfcSettingsErased;
}

s32 NetManager_InitDwc(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
        s32 v0;
        if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
            s32 t1 = ((s32 (*)(...))DWC_InitForProduction)(((u8 *)&data_02108134), 0x43533350, (u32)NetManager_DwcAlloc, (u32)NetManager_DwcFree);
            if (t1 == 3) {
                *(u8 *)((u8 *)p0 + 0x2c) = 1;
            }
            *(u8 *)((u8 *)p0 + 0x2d) = 1;
            v0 = 1;
        }
        if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
            s32 v2 = v0;
            if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
                s32 t3 = ((s32 (*)(...))DWC_InitForProduction)(((u8 *)&data_02108134), 0x43533350, (u32)NetManager_DwcAlloc, (u32)NetManager_DwcFree);
                if (t3 == 3) {
                    *(u8 *)((u8 *)p0 + 0x2c) = 1;
                }
                *(u8 *)((u8 *)p0 + 0x2d) = 1;
                v2 = 1;
            }
            if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
                ((s32 (*)(...))NetManager_EnsureDwcInit)(p0, v2);
            }
        }
    }
    return *(u8 *)((u8 *)p0 + 0x2c);
}

void NetManager_ClearDwcInitResult(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x2c) = 0;
}

#pragma thumb reset

/* w11: manager object at data_027e018c (0x02042b38 ctor). C++-only helpers. */

typedef void (*UnkCb_w11)(void *, void *);

extern "C" {
void *_ZnwmPv(u32 size, void *mem);
}

struct UnkObj_w11 {
    virtual void v0();
};

struct UnkMgr_w11 {
    void *f0;
    u8 *f4;
    void *f8;
    void *fc;
    void *f10;
    void *f14;
    u8 *f18;
    u8 *f1c;
    void *f20;
    u32 f24;
    UnkObj_w11 *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u8 q[8];
    u8 pad38[4];
    void *f3c;
    /* Inline member: CW keeps the `if (cb)` test when inlined with cb == 0. */
    inline void flush(void *ctx, UnkCb_w11 cb)
    {
        void *m;
        while ((m = (void *)NetEventQueue_Peek(q)) != 0) {
            if (cb != 0) {
                cb(ctx, m);
            }
            NetEventQueue_Remove(q, (u8 *)m);
        }
    }
};

#pragma thumb on

extern "C" {

BOOL NetManager_StartWfcLink(UnkMgr_w11 *o, u32 arg)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = (void *)NetHeap_Alloc((u8 *)o->f0, 0x3374, 0x42);
    p = _ZnwmPv(0x3374, o->f8);
    if (p != 0) {
        p = WfcLink_ctor((UnkStruct_wlobj *)p, (u32)o->f0, (u32)o->f4, (u32)o->q, (u32 *)arg, (u32)(*(u8 **)((u8 *)o + 4) + 0x440));
    }
    o->f18 = (u8 *)p;
    o->f28 = (UnkObj_w11 *)p;
    *(void **)((u8 *)p + 0x3190) = o->f20;
    WfcLink_RequestLogin((s32)o->f18);
    return TRUE;
}

}

#pragma thumb reset

/* w11: manager object at data_027e018c (0x02042b38 ctor). C++-only helpers. */

extern "C" {
}

#pragma thumb on

extern "C" {

BOOL NetManager_StartHostLink(UnkMgr_w11 *o, u8 a, u8 b)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = (void *)NetHeap_Alloc((u8 *)o->f0, 0x31e4, 0x43);
    p = _ZnwmPv(0x31e4, o->f8);
    if (p != 0) {
        p = WirelessHostLink_ctor((WirelessHostLink *)p, (u32)o->f0, (u32)o->f4, (u32)o->q);
    }
    o->f1c = (u8 *)p;
    o->f28 = (UnkObj_w11 *)p;
    *(void **)((u8 *)p + 0x3190) = o->f20;
    WirelessHostLink_RequestInit((s32)o->f1c, a, b);
    return TRUE;
}

}

#pragma thumb reset

/* w11: manager object at data_027e018c (0x02042b38 ctor). C++-only helpers. */

extern "C" {
}

#pragma thumb on

extern "C" {

BOOL NetManager_StartMultibootHost(UnkMgr_w11 *o)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = (void *)NetHeap_Alloc((u8 *)o->f0, 0x31e4, 0x43);
    p = _ZnwmPv(0x31e4, o->f8);
    if (p != 0) {
        p = WirelessHostLink_ctor((WirelessHostLink *)p, (u32)o->f0, (u32)o->f4, (u32)o->q);
    }
    o->f1c = (u8 *)p;
    o->f28 = (UnkObj_w11 *)p;
    WirelessHostLink_RequestInit((s32)p, 0, 4);
    o->f10 = (void *)NetHeap_Alloc((u8 *)o->f0, 0x3c, 0x44);
    p = _ZnwmPv(0x3c, o->f10);
    if (p != 0) {
        p = MultibootParent_ctor((MultibootParent *)p, (s32)o->f0);
    }
    o->f14 = p;
    *(void **)(o->f1c + 0x31dc) = p;
    return TRUE;
}

}

s32 NetManager_GetWfcLink(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x18);
}

s32 NetManager_GetHostLink(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x1c);
}

s32 NetManager_GetMultibootParent(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x14);
}

#pragma thumb reset

/* w11: manager object at data_027e018c (0x02042b38 ctor). C++-only helpers. */

extern "C" {
}

#pragma thumb on

extern "C" {

BOOL NetManager_CreateWfsShare(UnkMgr_w11 *o)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->fc = (void *)NetHeap_Alloc((u8 *)o->f0, 0x1c, 0x45);
    p = _ZnwmPv(0x1c, o->fc);
    if (p != 0) {
        p = (void *)WfsShare_ctor((u8 *)p, (s32)o->f0);
    }
    o->f20 = p;
    return TRUE;
}

}

s32 NetManager_GetWfsShare(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x20);
}

#pragma thumb reset

/* w11: manager object at data_027e018c (0x02042b38 ctor). C++-only helpers. */

extern "C" {
}

#pragma thumb on

extern "C" {

BOOL NetManager_StartClientLink(UnkMgr_w11 *o)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = (void *)NetHeap_Alloc((u8 *)o->f0, 0x3f1c, 0x47);
    p = _ZnwmPv(0x3f1c, o->f8);
    if (p != 0) {
        p = WirelessClientLink_ctor((WirelessClientLink *)p, (u32)o->f0, (u32)o->f4, (u32)o->q);
    }
    o->f24 = (u32)p;
    o->f28 = (UnkObj_w11 *)p;
    *(void **)((u8 *)p + 0x3190) = o->f20;
    WirelessClientLink_RequestInit((s32)o->f24);
    return TRUE;
}

}

s32 NetManager_GetClientLink(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x24);
}

s32 NetManager_GetLinkType(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x28);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = NetLink_GetType(t0);
    return t1;
}

s32 NetManager_Stop(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if (t0 != 0) {
        s32 t1 = MultibootParent_GetState((u8 *)t0);
        if (t1 != 0) {
            MultibootParent_Cancel((u8 *)*(u32 *)((u8 *)p0 + 0x14));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x20);
    if (t2 != 0) {
        s32 t3 = *(u32 *)((u8 *)t2 + 0x4);
        if (t3 != 0) {
            ((s32 (*)(...))WfsShare_End)(t2, t3);
        }
    }
    s32 t4 = *(u32 *)((u8 *)p0 + 0x4);
    if (t4 != 0) {
        NetSession_ClearTimedMessage(t4);
    }
    s32 t5 = *(u32 *)((u8 *)p0 + 0x28);
    if (t5 == 0) {
        return 1;
    }
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t5 + 0x10))(t5, *(u32 *)((u8 *)*(u32 *)t5 + 0x10));
    return 1;
}

#pragma thumb reset

/* w11: manager object at data_027e018c (0x02042b38 ctor). C++-only helpers. */

extern "C" {
}

#pragma thumb on

extern "C" {

static inline BOOL isBusy(void)
{
    if ((*(UnkMgr_w11 * *)data_027e018c)->f28 == 0) {
        return FALSE;
    }
    return NetLink_GetType((s32)(*(UnkMgr_w11 * *)data_027e018c)->f28);
}

BOOL NetManager_IsStopped(UnkMgr_w11 *o, BOOL force)
{
    if (isBusy()) {
        if (force) {
            NetManager_Update(o);
        }
        return FALSE;
    }
    o->flush(0, 0);
    return TRUE;
}

}

#pragma thumb reset

/* w11: manager object at data_027e018c (0x02042b38 ctor). C++-only helpers. */

extern "C" {
}

#pragma thumb on

extern "C" {

void NetManager_Update(UnkMgr_w11 *o)
{
    if (o->f20 != 0) {
        WfsShare_Update((WfsShare *)o->f20);
    }
    if (o->f28 != 0) {
        NetLink_WakeThread((s32)o->f28);
        NetSession_Update(o->f4);
        if (!NetLink_IsRunning((u8 *)o->f28)) {
            o->f28->v0();
            if (o->f14 != 0) {
                MultibootParent_dtor((u8 *)o->f14);
                NetHeap_Free((u8 *)o->f0, (s32)o->f10);
            }
            o->f14 = 0;
            o->f10 = 0;
            if (o->f20 != 0) {
                NetHeap_Free((u8 *)o->f0, (s32)o->fc);
            }
            o->f20 = 0;
            o->fc = 0;
            NetHeap_Free((u8 *)o->f0, (s32)o->f8);
            o->f28 = 0;
            o->f24 = 0;
            o->f1c = 0;
            o->f18 = 0;
            o->f14 = 0;
            NetSession_Reset(o->f4);
        }
    }
}

}

void NetManager_DispatchEvents(u8 *o, void *ctx, UnkCb_020430ec cb)
{
    void *m;
    while ((m = (void *)NetEventQueue_Peek(o + 0x30)) != NULL) {
        if (cb != NULL) {
            cb(ctx, m);
        }
        NetEventQueue_Remove(o + 0x30, (u8 *)m);
    }
}

void NetManager_unk_02043120(void) {
}

struct UnkStruct_02043124 {
    u8 pad[0x30];
    u8 q[8];
    inline void flush(void *ctx, UnkCb_02043124 cb)
    {
        void *m;
        while ((m = (void *)NetEventQueue_Peek(q)) != 0) {
            if (cb != 0) {
                cb(ctx, m);
            }
            ((void (*)(void *, void *))NetEventQueue_Remove)(q, m);
        }
    }
};

extern "C" void NetManager_ClearEvents(UnkStruct_02043124 *o)
{
    o->flush(0, 0);
}

s32 NetManager_GetSession(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x4);
}

s32 NetManager_GetLinkLevel(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x28);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
    return t1;
}

s32 NetManager_GetLinkState(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x28);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = NetLink_GetState((u8 *)t0);
    return t1;
}

void NetManager_RunWfcUtility(void **o)
{
    OSOwnerInfo info;
    s32 lang;
    void *p = (void *)NetHeap_Alloc((u8 *)o[0], 0x40000, 0x48);
    if (p != NULL) {
        OS_GetOwnerInfo(&info);
        switch (info.language) {
        case 1:
            lang = 1;
            break;
        case 2:
            lang = 2;
            break;
        case 4:
            lang = 4;
            break;
        case 3:
            lang = 3;
            break;
        case 5:
            lang = 5;
            break;
        default:
            lang = 1;
            break;
        }
        DWC_StartUtility(p, lang, 0);
        NetHeap_Free((u8 *)o[0], (s32)p);
    }
}

#pragma thumb reset

struct UnkObj_020431e4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(s32, s32, s32);
};

struct UnkStruct_020431e4_NetManager_SendData {
    u8 pad[0x28];
    UnkObj_020431e4 *obj;
};

#pragma thumb on
extern "C" void NetManager_SendData(UnkStruct_020431e4_NetManager_SendData *p, s32 a, s32 b, s32 c)
{
    if (p->obj != NULL)
        p->obj->v5(a, b, c);
}
#pragma thumb reset

struct UnkObj_020431f4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(s32, s32, s32);
};

struct UnkStruct_020431f4_NetManager_SendPacket {
    u8 pad[0x28];
    UnkObj_020431f4 *obj;
};

#pragma thumb on
extern "C" void NetManager_SendPacket(UnkStruct_020431f4_NetManager_SendPacket *p, s32 a, s32 b, s32 c)
{
    if (p->obj == NULL)
        return;
    p->obj->v6(a, b, c);
}

void *NetManager_DwcAlloc(void *self, u32 size, u32 align)
{
    void *p = NetHeap_AllocAligned((NetHeap *)*(*(void ** *)data_027e018c), size, align, 0x3c);
    if (p == NULL) {
        OS_Terminate();
    }
    return p;
}

void NetManager_DwcFree(void *self, void *p) {
    NetHeap_Free((u8 *)*(u32 *)*(u32 *)data_027e018c, (s32)p);
}

#pragma thumb reset

