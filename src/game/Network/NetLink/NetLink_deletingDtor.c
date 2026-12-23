#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vtbl;
    u32 f4;
    void *f8;
    u8 padc[0x3014 - 0xc];
    u8 thread[0x30d4 - 0x3014];
    u8 mq[0x20];
} UnkStruct_func_020433d0;

extern u8 NetLink_vtable[];
extern s32 sNetMessageCount;
void OS_DestroyThread(void *th);
BOOL OS_ReceiveMessage(void *mq, void **msg, s32 flags);
void NetHeap_Free(void *heap, void *p);
void OS_Terminate(void);
void _ZdlPv(void *p);

UnkStruct_func_020433d0 *NetLink_deletingDtor(UnkStruct_func_020433d0 *o)
{
    void *msg;
    o->vtbl = NetLink_vtable;
    OS_DestroyThread(o->thread);
    while (OS_ReceiveMessage(o->mq, &msg, 0)) {
        sNetMessageCount--;
        NetHeap_Free(o->f8, msg);
    }
    if (sNetMessageCount != 0) {
        OS_Terminate();
    }
    _ZdlPv(o);
    return o;
}

#pragma thumb reset
