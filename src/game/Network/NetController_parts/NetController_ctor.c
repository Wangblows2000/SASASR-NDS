// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/NetController.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Racer/Racer.h"

#pragma thumb on

typedef struct {
    s32 f0;
    u8 pad4[0x44 - 4];
} UnkEnt_0201b280;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
    u8 pad44[0x68 - 0x44];
} UnkSlot_0201b280;

typedef struct {
    UnkStruct_0201b280 *owner;
    u8 pad4[0x40 - 4];
} UnkHead_0201b280;

inline void *operator new(unsigned long, void *p) { return p; }

struct UnkSub_0201b280 {
    UnkStruct_0201b280 *owner;
    UnkSub_0201b280() {}
    u8 pad4[0x144 - 4];
    s32 f144;
    s32 f148;
    s32 f14c;
    s32 f150;
    u8 f154;
};

struct UnkStruct_0201b280 {
    void *vt;
    u8 *f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 pad20[0x44 - 0x20];
    UnkEnt_0201b280 ents[30];
    UnkEnt_0201b280 *ptrs[30];
    s32 f8b4;
    s32 f8b8;
    u8 f8bc;
    u8 pad8bd[3];
    UnkSub_0201b280 *f8c0;
};

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
} UnkRec_0201b280;

typedef struct {
    s32 cur;
    u8 pad4[8];
    UnkRec_0201b280 *recs;
} UnkG94_0201b280;

extern "C" {
void *_Znwm(u32 size);

}

extern "C" UnkStruct_0201b280 *NetController_ctor(UnkStruct_0201b280 *p, u8 *a1) {
    UnkSub_0201b280 *q;
    u32 i;
    UnkRec_0201b280 *r;

    p->f8 = 0;
    p->fc = 0;
    p->f10 = 0;
    p->f14 = 0;
    p->f18 = 0;
    p->f1c = 0;
    p->f4 = a1;
    p->vt = NetController_vtable;
    p->f8c0 = new (_Znwm(0x158)) UnkSub_0201b280;
    p->f8c0->owner = p;
    r = &(*(UnkG94_0201b280 * *)&gTrackTable)->recs[(*(UnkG94_0201b280 * *)&gTrackTable)->cur];
    if (r->f18 == 2 && r->f1c == 0) {
        p->f8bc = 1;
    } else {
        p->f8bc = 0;
    }
    for (i = 0; i < 30; i++) {
        p->ptrs[i] = &p->ents[i];
        p->ents[i].f0 = -1;
    }
    p->f8b4 = 0;
    p->f8b8 = 0x10;
    q = p->f8c0;
    for (i = 0; i < 3; i++) {
        ((UnkSlot_0201b280 *)q)[i].f40 = -1;
    }
    q->f150 = 0x100;
    q->f148 = 0;
    q->f14c = 0;
    q->f144 = 0xc;
    q->f154 = 1;
    ((void (*)(void *, s32, void *, void (*)()))NetSession_SetPlayerDataCallback)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c)), *(s32 *)(p->f4 + 0xba0), p, ((void (*)(void))NetController_OnPacket));
    return p;
}

#pragma thumb reset
