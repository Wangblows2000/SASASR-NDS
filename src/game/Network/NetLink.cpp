// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/NetLink.h"
#include "game/Network/NetHeap.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"

extern "C" void _ZdlPv(void *p);

#pragma thumb on

UnkStruct_0204323c *NetLink_ctor(UnkStruct_0204323c *o, u32 a, u32 b, u32 c, u32 d)
{
    o->vtbl = NetLink_vtable;
    o->a = a;
    o->f8 = b;
    o->fc = d;
    o->f4 = c;
    o->f3189 = ((u32 (*)(u32))OS_GetThreadPriority)(OSi_ThreadInfo.f4) > 15 ? 1 : 0;
    o->f318a = 0;
    o->f317c = 0;
    o->f3178 = 0;
    o->f3184 = 0;
    o->f3180 = 0;
    o->f3188 = 0;
    OS_InitMessageQueue(o->mq, (s32)o->msgs, 0x20);
    OS_CreateThread((OSThread *)o->thread, ((void (*)(void *))NetLink_ThreadMain), (u32)o, (u32)(o->stack + sizeof(o->stack)), 0x3000, 15);
    OS_WakeupThreadDirect(o->thread);
    o->f10 = 0;
    o->f318c = 0;
    o->f3190 = 0;
    return o;
}

#pragma thumb reset

struct UnkObj_020432e0 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual BOOL v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24(void *msg);
    virtual void v28();

    u32 f4;
    void *f8;
    u8 padc[0x30d4 - 0xc];
    u8 mq[0x3178 - 0x30d4];
    u8 q[0x3189 - 0x3178];
    u8 b3189;
    u8 b318a;
};

#pragma thumb on
extern "C" void NetLink_ThreadMain(UnkObj_020432e0 *o)
{
    void *msg;
    for (;;) {
        if (*(u8 *)((u8 *)o + 0x3189) && !*(u8 *)((u8 *)o + 0x318a))
            ((void (*)(void *))OS_SleepThread)((u8 *)o + 0x3178);
        else
            OS_Sleep(0x10);
        if (o->v0c())
            continue;
        o->v28();
        while (((BOOL (*)(void *, void **, s32))OS_ReceiveMessage)((u8 *)o + 0x30d4, &msg, 0)) {
            void *m = msg;
            o->v24(m);
            sNetMessageCount--;
            ((void (*)(void *, void *))NetHeap_Free)(o->f8, m);
        }
    }
}

NetLink *NetLink_dtor(NetLink *o)
{
    void *msg;
    o->vtable = (const struct NetLink_vtbl *)NetLink_vtable;
    OS_DestroyThread(((u8 *)&o->thread));
    while (OS_ReceiveMessage((OSMessageQueue *)((u8 *)&o->messageQueue), &msg, 0)) {
        sNetMessageCount--;
        NetHeap_Free((u8 *)o->heap, (s32)msg);
    }
    if (sNetMessageCount != 0) {
        OS_Terminate();
    }
    return o;
}

NetLink *NetLink_deletingDtor(NetLink *o)
{
    void *msg;
    o->vtable = (const struct NetLink_vtbl *)NetLink_vtable;
    OS_DestroyThread(((u8 *)&o->thread));
    while (OS_ReceiveMessage((OSMessageQueue *)((u8 *)&o->messageQueue), &msg, 0)) {
        sNetMessageCount--;
        NetHeap_Free((u8 *)o->heap, (s32)msg);
    }
    if (sNetMessageCount != 0) {
        OS_Terminate();
    }
    _ZdlPv(o);
    return o;
}

NetLink *NetLink_dtorBase(NetLink *o)
{
    void *msg;
    o->vtable = (const struct NetLink_vtbl *)NetLink_vtable;
    OS_DestroyThread(((u8 *)&o->thread));
    while (OS_ReceiveMessage((OSMessageQueue *)((u8 *)&o->messageQueue), &msg, 0)) {
        sNetMessageCount--;
        NetHeap_Free((u8 *)o->heap, (s32)msg);
    }
    if (sNetMessageCount != 0) {
        OS_Terminate();
    }
    return o;
}

void NetLink_CallMpStartCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x318c);
    if (t0 != 0) {
        ((s32 (*)(...))t0)(p1, p1, t0);
    }
}

s32 NetLink_GetState(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x10);
}

UnkMsg_020434b0 *NetLink_NewMessage(u8 *o, u16 size)
{
    UnkMsg_020434b0 *m;
    sNetMessageCount++;
    m = ((UnkMsg_020434b0 * (*)(void *, u32, u16))NetHeap_Alloc)(*(void **)(o + 8), 4, size + 0x14);
    m->size = size;
    m->f0 = 0;
    return m;
}

UnkMsg_020434d8 *NetLink_NewDataMessage(u8 *o, u16 size, u16 b)
{
    UnkMsg_020434d8 *m;
    sNetMessageCount++;
    m = ((UnkMsg_020434d8 * (*)(void *, u32, u16))NetHeap_Alloc)(*(void **)(o + 8), b + 4, size + 0x14);
    m->size = size;
    m->f0 = b;
    return m;
}

s32 NetLink_GetType(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x3174);
}

s32 NetLink_IsRunning(u8 *p0) {
    s32 t0 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0xc))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0xc));
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

BOOL NetLink_PostMessage(NetLink *o, void *msg, s32 max)
{
    s32 n = 0;
    while (!OS_SendMessage((OSMessageQueue *)((u8 *)&o->messageQueue), msg, 0)) {
        n++;
        if (max >= 0 && n > max) {
            sNetMessageCount--;
            NetHeap_Free((u8 *)o->heap, (s32)msg);
            return FALSE;
        }
        if (o->usesWakeQueue != 0 && o->isFreeRunning == 0) {
            OS_WakeupThread((OSThreadQueue *)&o->wakeQueue.head);
        }
    }
    return TRUE;
}

void NetLink_WakeThread(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x3189) != 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x318a);
        if (t0 == 0) {
            ((s32 (*)(...))OS_WakeupThread)(((u8 *)p0 + 0x3178), t0);
        }
    }
}

void NetLink_SetFreeRunning(s32 p0, s32 p1) {
    if (*(u8 *)((u8 *)p0 + 0x318a) != (s32)p1) {
        *(u8 *)((u8 *)p0 + 0x318a) = p1;
        if ((s32)p1 != 0) {
            ((s32 (*)(...))OS_WakeupThread)(((u8 *)p0 + 0x3178), p1);
        }
    }
}

void NetLink_SignalCallbackDone(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    *(u8 *)((u8 *)p0 + 0x3188) = 1;
    ((s32 (*)(...))OS_WakeupThread)(((u8 *)p0 + 0x3180), 1);
    OS_RestoreInterrupts(t0);
}

void NetLink_WaitCallback(NetLink *o, BOOL wait)
{
    while (o->isCallbackDone == 0) {
        if (wait) {
            OS_SleepThread((s32)&o->callbackQueue.head);
        } else {
            OS_YieldThread();
        }
    }
    o->isCallbackDone = 0;
}

#pragma thumb reset

