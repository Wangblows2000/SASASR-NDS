#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vtbl;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 stack[0x3000];
    u8 thread[0x30d4 - 0x3014];
    u8 mq[0x20];
    void *msgs[0x20];
    u32 a;
    u32 f3178;
    u32 f317c;
    u32 f3180;
    u32 f3184;
    u8 f3188;
    u8 f3189;
    u8 f318a;
    u8 pad318b;
    u32 f318c;
    u32 f3190;
} UnkStruct_0204323c;

typedef struct {
    u32 f0;
    u32 f4;
} UnkG_0204323c;

extern u8 NetLink_vtable[];
extern UnkG_0204323c OSi_ThreadInfo;
u32 OS_GetThreadPriority(u32 x);
void OS_InitMessageQueue(void *mq, void **msgs, s32 n);
void OS_CreateThread(void *th, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void OS_WakeupThreadDirect(void *th);
void NetLink_ThreadMain(void *arg);

UnkStruct_0204323c *NetLink_ctor(UnkStruct_0204323c *o, u32 a, u32 b, u32 c, u32 d)
{
    o->vtbl = NetLink_vtable;
    o->a = a;
    o->f8 = b;
    o->fc = d;
    o->f4 = c;
    o->f3189 = OS_GetThreadPriority(OSi_ThreadInfo.f4) > 15 ? 1 : 0;
    o->f318a = 0;
    o->f317c = 0;
    o->f3178 = 0;
    o->f3184 = 0;
    o->f3180 = 0;
    o->f3188 = 0;
    OS_InitMessageQueue(o->mq, o->msgs, 0x20);
    OS_CreateThread(o->thread, NetLink_ThreadMain, o, o->stack + sizeof(o->stack), 0x3000, 15);
    OS_WakeupThreadDirect(o->thread);
    o->f10 = 0;
    o->f318c = 0;
    o->f3190 = 0;
    return o;
}

#pragma thumb reset
