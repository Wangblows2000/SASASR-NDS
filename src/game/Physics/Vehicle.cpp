// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Physics/Vehicle.h"
#include "game/Entities/Entity.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"

typedef struct Elem_02018784 Elem_02018784;
typedef struct UnkStruct_0201892c_blk UnkStruct_0201892c_blk;

struct UnkStruct_0201892c_blk { u32 w[9]; };

struct Elem_02018784 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    s32 f20;
    u8 f24;
    u8 pad25[0x74 - 0x25];
    s32 f74;
};

extern "C" void _ZdlPv(void *p);

struct Vec_02018784 {
    s32 x, y, z;
    Vec_02018784() {}
    Vec_02018784(s32 a, s32 b, s32 c) { x = a; y = b; z = c; }
};

struct Obj_02018784_Vehicle_ctor {
    void *vtbl;
    u8 pad4[0x50 - 4];
    s32 f50;
    s32 f54;
    s32 f58;
    u8 pad5c[0xd4 - 0x5c];
    u8 fd4;
    u8 fd5;
    u8 padd6[2];
    s32 mtx[12];
    u8 pad108[0x120 - 0x108];
    u8 f120;
    u8 f121;
    u8 pad122[2];
    s32 f124;
    s32 f128;
    u8 pad12c[0x138 - 0x12c];
    u8 f138;
    u8 pad139[3];
    s32 f13c;
    s32 f140;
    s32 f144;
    Vec_02018784 v148[4];
    Vec_02018784 v178[4];
    u8 pad1a8[0x1c0 - 0x1a8];
    s32 f1c0;
    s32 f1c4;
    s32 f1c8;
    u8 f1cc;
    u8 pad1cd[0x21c - 0x1cd];
    s32 f21c;
    Elem_02018784 a[4];
    Elem_02018784 b[4];
    u8 pad5e0[0x5f8 - 0x5e0];
    s32 f5f8;
    s32 f5fc;
    s32 f600;
    u8 f604;
    u8 pad605[0x654 - 0x605];
    s32 f654;
};

#pragma thumb on

static inline void SetV_02018784(s32 *d, s32 x, s32 y, s32 z) {
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

extern "C" Obj_02018784_Vehicle_ctor *Vehicle_ctor(Obj_02018784_Vehicle_ctor *o) {
    Vec_02018784 v0;
    Vec_02018784 v1;
    Vec_02018784 v2;
    Vec_02018784 v3;
    Elem_02018784 *e;
    Vec_02018784 *row;
    int i;

    Entity_ctor((Entity *)o);
    o->vtbl = Vehicle_vtable;
    o->f50 = 0;
    o->fd4 = 1;
    o->fd5 = 0;
    o->f54 = 0;
    o->f58 = 0;
    o->f120 = 0;
    o->f121 = 0;
    o->f124 = 0;
    o->f128 = 0;
    o->f138 = 0;
    o->f13c = 0;
    o->f140 = 0;
    o->f144 = 0;
    o->f1c4 = 0;
    o->f1c8 = 0;
    o->f1cc = 0;
    o->f21c = 0;
    e = o->a;
    do {
        e->f1c = 0;
        e->f20 = 0;
        e->f24 = 0;
        e->f74 = 0;
        e++;
    } while (e < o->a + 4);
    e = o->b;
    do {
        e->f1c = 0;
        e->f20 = 0;
        e->f24 = 0;
        e->f74 = 0;
        e++;
    } while (e < o->b + 4);
    o->f5fc = 0;
    o->f600 = 0;
    o->f604 = 0;
    o->f654 = 0;
    MTX_Identity33_(o->mtx);
    o->f1c0 = 1;
    o->f5f8 = 4;
    row = (Vec_02018784 *)o->mtx + 1;
    for (i = 0; i < 4; i++) {
        o->b[i].f18 = 2;
        o->b[i].f20 = 1;
        o->v148[i] = *row;
        o->a[i].f18 = 1;
    }
    SetV_02018784((s32 *)&v0, 0x23000, 0x14000, 0x50000);
    o->v178[0] = v0;
    SetV_02018784((s32 *)&v1, -0x23000, 0x14000, 0x50000);
    o->v178[1] = v1;
    SetV_02018784((s32 *)&v2, 0x23000, 0x14000, -0x50000);
    o->v178[2] = v2;
    SetV_02018784((s32 *)&v3, -0x23000, 0x14000, -0x50000);
    o->v178[3] = v3;
    return o;
}

#pragma thumb reset

static inline void VecCopy(VecFx32 *d, const VecFx32 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

#pragma thumb on
void Vehicle_ResetMotion(Vehicle *p) {
    int i;
    VecCopy(&p->lastSweptPos, &p->pos);
    VecCopy(&p->prevBodyPos, &p->pos);
    VecCopy(&p->bodyPos, &p->pos);
    (*(UnkStruct_0201892c_blk *)&p->bodyRot) = (*(UnkStruct_0201892c_blk *)&p->rot);
    p->groundRay.hit = 0;
    p->airTime = 0;
    p->forceProbe = 1;
    p->isBlocked = 0;
    for (i = 0; i < 4; i++) {
        VecCopy(&p->wallRoots[i], &p->pos);
    }
}

s32 Vehicle_dtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    return (s32)p0;
}

s32 Vehicle_deletingDtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

