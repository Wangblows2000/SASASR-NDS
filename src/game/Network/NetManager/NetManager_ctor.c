#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4;
    u8 pad8[0x14 - 8];
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
    u32 f34;
    u8 pad38[4];
    void *f3c;
} UnkStruct_02042b38;

extern UnkStruct_02042b38 *data_027e018c;
void Heap_Push(s32 id);
void Heap_Pop(void);
void *_Znwm(u32 size);
void *NetHeap_ctor(void *p, u32 size);
void NetEventQueue_SetHeap(void *p, void *h);
void *NetSession_ctor(void *p, void *a, void *b);
void *RequestLimiter_ctor(void *p);

UnkStruct_02042b38 *NetManager_ctor(UnkStruct_02042b38 *o)
{
    void *p;
    o->f30 = 0;
    o->f34 = 0;
    data_027e018c = o;
    o->f2c = 0;
    o->f2d = 0;
    o->f24 = 0;
    o->f28 = 0;
    o->f1c = 0;
    o->f18 = 0;
    o->f14 = 0;
    o->f20 = 0;
    Heap_Push(0);
    p = _Znwm(8);
    if (p != NULL) {
        p = NetHeap_ctor(p, 0x4c000);
    }
    o->f0 = p;
    NetEventQueue_SetHeap(&o->f30, p);
    p = _Znwm(0x470);
    if (p != NULL) {
        p = NetSession_ctor(p, o->f0, &o->f30);
    }
    o->f4 = p;
    p = _Znwm(0x2c);
    if (p != NULL) {
        p = RequestLimiter_ctor(p);
    }
    o->f3c = p;
    Heap_Pop();
    return o;
}

#pragma thumb reset
