#include <nitro/types.h>

#pragma thumb on

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} Vec_0200fdfc;

typedef struct {
    void *vt;
    void *owner;
} Base_0200fdfc;

typedef struct {
    Base_0200fdfc b;
    Vec_0200fdfc v[6];
    s32 f50;
    s32 f54;
    s32 f58;
} Q_0200fdfc;

typedef struct {
    Base_0200fdfc b;
    u8 pad8[0xc];
    s32 f14;
    s32 f18;
    u8 pad1c[0x20];
    s32 f3c;
    s32 f40;
    u8 f44;
} C_0200fdfc;

typedef struct {
    Base_0200fdfc b;
    u8 f8;
    u8 pad9[0xf];
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
} D_0200fdfc;

typedef struct {
    u8 pad0[0x12];
    u8 f12;
} Disp_0200fdfc;

typedef struct {
    Base_0200fdfc *f0;
    D_0200fdfc *f4;
    u8 pad8[8];
    Base_0200fdfc *f10;
    Q_0200fdfc *f14;
    C_0200fdfc *f18;
    Base_0200fdfc *f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    u8 pad50[0x30];
    u8 f80;
    u8 pad81[3];
    s32 f84;
    s32 f88;
} UnkStruct_0200fdfc;

extern Disp_0200fdfc *gScreenFade;
extern u8 PathCamera_vtable[];
extern u8 TopDownCamera_vtable[];
extern u8 OrbitCamera_vtable[];
extern u8 TracksideCamera_vtable[];
extern void *gTrack;
void ScreenFade_SetLevel(Disp_0200fdfc *, s32, s32);
void ScreenFade_FadeTo(Disp_0200fdfc *, s32, s32, s32);
void *_Znwm(u32);
Base_0200fdfc *ChaseCamera_ctor(void *);
s32 Track_GetPrevPathNode(void *, s32);

static inline void ZeroVec(Vec_0200fdfc *s) {
    s->x = 0;
    s->y = 0;
    s->z = 0;
}

UnkStruct_0200fdfc *CameraManager_ctor(UnkStruct_0200fdfc *o) {
    s32 i;
    Base_0200fdfc *a;
    Q_0200fdfc *q;
    Base_0200fdfc *b;
    C_0200fdfc *c;
    D_0200fdfc *d;

    o->f20 = 7;
    o->f4c = 0xa000;
    o->f24 = 0;
    o->f28 = 0;
    o->f2c = 0;
    o->f30 = 0;
    o->f34 = 0x1000;
    o->f38 = 0;
    o->f3c = 0;
    o->f40 = 0;
    o->f44 = 0x1000;
    o->f48 = 0;
    o->f80 = 1;
    o->f84 = 0;
    o->f88 = 0;
    gScreenFade->f12 = 1;
    ScreenFade_SetLevel(gScreenFade, 0x7fff, 0x1f);
    ScreenFade_FadeTo(gScreenFade, 0x7fff, 0, 0x1000);
    for (i = 0; i < 7; i++) {
        ((void **)o)[i] = 0;
    }
    a = (Base_0200fdfc *)_Znwm(0xb4);
    if (a != NULL) {
        a = ChaseCamera_ctor(a);
    }
    o->f0 = a;
    a->owner = o;
    q = (Q_0200fdfc *)_Znwm(0x60);
    if (q != NULL) {
        s32 t5[3];
        s32 t6[3];
        s32 t3[3];
        s32 t4[3];
        s32 t1[3];
        s32 t2[3];
        q->b.owner = 0;
        q->b.vt = PathCamera_vtable;
        ZeroVec(&q->v[0]);
        ZeroVec(&q->v[1]);
        ZeroVec(&q->v[2]);
        ZeroVec(&q->v[3]);
        ZeroVec(&q->v[4]);
        ZeroVec(&q->v[5]);
        ZeroVec((Vec_0200fdfc *)t1);
        ZeroVec((Vec_0200fdfc *)t2);
        ZeroVec((Vec_0200fdfc *)t3);
        ZeroVec((Vec_0200fdfc *)t4);
        ZeroVec((Vec_0200fdfc *)t5);
        ZeroVec((Vec_0200fdfc *)t6);
        q->f54 = 0;
        for (i = 0; i < 10; i++) {
            q->f54 = Track_GetPrevPathNode(gTrack, q->f54);
        }
        q->f50 = 0;
        q->f58 = 0;
    }
    o->f14 = q;
    q->b.owner = o;
    b = (Base_0200fdfc *)_Znwm(8);
    if (b != NULL) {
        b->owner = 0;
        b->vt = TopDownCamera_vtable;
    }
    o->f10 = b;
    b->owner = o;
    c = (C_0200fdfc *)_Znwm(0x48);
    if (c != NULL) {
        c->b.owner = 0;
        c->b.vt = OrbitCamera_vtable;
        c->f14 = 0x64000;
        c->f3c = 0x8000;
        c->f40 = 0xf000;
        c->f18 = 0xabcdef;
        c->f44 = 0;
    }
    o->f18 = c;
    c->b.owner = o;
    d = (D_0200fdfc *)_Znwm(0x28);
    if (d != NULL) {
        d->b.owner = 0;
        d->b.vt = TracksideCamera_vtable;
        d->f8 = 1;
        d->f18 = 0;
        d->f1c = -1;
        d->f20 = 0;
        d->f24 = 0;
    }
    o->f4 = d;
    d->b.owner = o;
    o->f1c = o->f0;
    return o;
}

#pragma thumb reset
