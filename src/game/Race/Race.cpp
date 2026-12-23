// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/Race.h"
#include "engine/Core/NameHash.h"
#include "game/AllStar/ASFXProp.h"
#include "game/Entities/BoostPad.h"
#include "game/Entities/Collectible.h"
#include "game/Entities/Debris.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/Entities/Gate.h"
#include "game/Entities/MissionEndMarker.h"
#include "game/Entities/Prop.h"
#include "game/Entities/ReplayCamera.h"
#include "game/Entities/Trap.h"
#include "game/HUD/MinimapItem.h"
#include "game/Items/Pickup.h"
#include "game/Items/Projectile.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Blk_0202fcf0 Blk_0202fcf0;

struct Blk_0202fcf0 {
    s32 w[9];
};

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

// Race_ctor main 0x0202fcf0: diff 85 bytes, 54 insns, 244/244 bytes, cc dsi/1.1, from src/w174/Race_ctor.c 2026-12-13T22:47:04

struct Vec_0202fcf0 {
    fx32 x, y, z;
    Vec_0202fcf0() {}
    Vec_0202fcf0(fx32 a, fx32 b, fx32 c) { x = a; y = b; z = c; }
};

struct UnkStruct_0202fcf0_Race_ctor {
    void *vtbl;
    u8 pad4[0x48 - 0x4];
    s32 f48;
    u8 pad4c[0x64 - 0x4c];
    s32 f64;
    u8 pad68[0x168 - 0x68];
    s32 f168;
    u8 pad16c[0x26c - 0x16c];
    s32 f26c;
    s32 f270;
    u8 pad274[0x78c - 0x274];
    u8 f78c;
    u8 f78d;
    u8 f78e;
    u8 f78f;
    s32 f790;
    u8 f794;
    u8 pad795[3];
    s32 f798;
    u8 pad79c[0x7a4 - 0x79c];
    u8 f7a4;
    u8 pad7a5[0x7ac - 0x7a5];
    s32 f7ac;
    s32 f7b0;
    s32 f7b4;
    u8 pad7b8[0x7d0 - 0x7b8];
    Vec_0202fcf0 vecs[4];
    Blk_0202fcf0 blks[4];
    u8 pad890[0x890 - 0x890];
    u8 f890;
};

#pragma thumb on

static inline void VecSet_0202fcf0(Vec_0202fcf0 *v, fx32 x, fx32 y, fx32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

extern "C" UnkStruct_0202fcf0_Race_ctor *Race_ctor(UnkStruct_0202fcf0_Race_ctor *p)
{
    s32 i;
    p->vtbl = Race_vtable;
    p->f78c = 0;
    p->f78e = 0;
    p->f794 = 1;
    p->f78d = 1;
    p->f78f = 0;
    p->f64 = 0;
    p->f168 = 0;
    p->f26c = 0;
    p->f270 = 0;
    p->f48 = 0;
    p->f798 = 0;
    p->f790 = -1;
    p->f7b0 = 0;
    p->f7b4 = 0;
    p->f7a4 = 0;
    p->f7ac = 0;
    for (i = 0; i < 8; i++)
        gRacers[i] = 0;
    p->f890 = 0;
    {
        fx32 v[3];
        Blk_0202fcf0 m;
        i = 0;
        m = (*(const Blk_0202fcf0 *)&kMtx33Identity);
        for (; i < 4; i++) {
            VecSet_0202fcf0((Vec_0202fcf0 *)v, 0, 0, 0);
            p->vecs[i].x = v[0];
            p->vecs[i].y = v[1];
            p->vecs[i].z = v[2];
            p->blks[i] = m;
        }
    }
    gTrack = 0;
    return p;
}

void Race_dtor(void) {
}

s32 Race_deletingDtor(s32 p0) {
    ((void (*)(...))_ZdlPv)();
    return (s32)p0;
}

static inline void Reg_0202fdf4(const char *s, void (*fn)(void), BOOL flag) {
    NameHash h;
    h.hash = ((u32 (*)(NameHash *, const char *))NameHash_FromString)(&h, s);
    EntityManager_RegisterType((EntityManager *)(*(void * *)&data_027e0060), h, (u32)fn, flag);
}

void Race_RegisterEntityTypes(void) {
    Reg_0202fdf4(data_02106c70, Track_Create, FALSE);
    Reg_0202fdf4(data_02106c78, Racer_Create, FALSE);
    Reg_0202fdf4(data_02106c68, ((void (*)(void))Prop_Create), FALSE);
    Reg_0202fdf4(data_02106cb4, ((void (*)(void))Projectile_Create), FALSE);
    Reg_0202fdf4(data_02106c80, ((void (*)(void))Pickup_Create), FALSE);
    Reg_0202fdf4(data_02106c90, ((void (*)(void))BoostPad_Create), FALSE);
    Reg_0202fdf4(data_02106cf4, ((void (*)(void))ReplayCamera_Create), TRUE);
    Reg_0202fdf4(data_02106cc0, ((void (*)(void))PointLight_Create), TRUE);
    Reg_0202fdf4(data_02106d48, ((void (*)(void))DirectionalLight_Create), TRUE);
    Reg_0202fdf4(data_02106c88, ((void (*)(void))Debris_Create), FALSE);
    Reg_0202fdf4(data_02106d14, ((void (*)(void))LevelProperties_Create), TRUE);
    Reg_0202fdf4(data_02106d04, ((void (*)(void))TriggerLocator_Create), TRUE);
    Reg_0202fdf4(data_02106c60, ((void (*)(void))Gate_Create), FALSE);
    Reg_0202fdf4(data_02106c58, ((void (*)(void))Trap_Create), FALSE);
    Reg_0202fdf4(data_02106ce4, ((void (*)(void))JumpLauncher_Create), TRUE);
    Reg_0202fdf4(data_02106ccc, ((void (*)(void))JumpTarget_Create), TRUE);
    Reg_0202fdf4(data_02106cd8, ((void (*)(void))Collectible_Create), FALSE);
    Reg_0202fdf4(data_02106d34, ((void (*)(void))MissionEndMarker_Create), FALSE);
    Reg_0202fdf4(data_02106ca8, ((void (*)(void))Firework_Create), FALSE);
    Reg_0202fdf4(data_02106c9c, ((void (*)(void))ASFXProp_Create), FALSE);
}

void Track_Create(void) {
    s32 t0 = (s32)_Znwm(0x2724);
    if (t0 != 0) {
        ((s32 (*)(...))Track_ctor)();
    }
}

void Racer_Create(void) {
    s32 t0 = (s32)_Znwm(0xc74);
    if (t0 != 0) {
        ((s32 (*)(...))Racer_ctor)();
    }
}

s32 Prop_Create(void) {
    s32 t0 = (s32)_Znwm(0x6c);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)Prop_vtable;
        *(u32 *)((u8 *)t0 + 0x50) = -1;
        *(u32 *)((u8 *)t0 + 0x64) = 0;
        *(u32 *)((u8 *)t0 + 0x68) = 0;
    }
    return t0;
}

s32 Projectile_Create(void) {
    s32 t0 = (s32)_Znwm(0xe0);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)Projectile_vtable;
        *(u32 *)((u8 *)t0 + 0x5c) = 0;
        *(u32 *)((u8 *)t0 + 0x60) = 0x1000;
        *(u32 *)((u8 *)t0 + 0x64) = 0;
        *(u8 *)(t0 + 0x68) = 1;
        ((s32 (*)(...))MinimapItem_ctor)((t0 + 0x70), 1);
    }
    return t0;
}

s32 Pickup_Create(void) {
    s32 t0 = (s32)_Znwm(0x8c);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)Pickup_vtable;
    }
    return t0;
}

s32 BoostPad_Create(void) {
    s32 t0 = (s32)_Znwm(0x5c);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)BoostPad_vtable;
    }
    return t0;
}

s32 ReplayCamera_Create(void) {
    s32 t0 = (s32)_Znwm(0x54);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)ReplayCamera_vtable;
    }
    return t0;
}

s32 PointLight_Create(void) {
    s32 t0 = (s32)_Znwm(0x5c);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)PointLight_vtable;
    }
    return t0;
}

s32 DirectionalLight_Create(void) {
    s32 t0 = (s32)_Znwm(0x54);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)DirectionalLight_vtable;
    }
    return t0;
}

s32 Debris_Create(void) {
    s32 t0 = (s32)_Znwm(0x14c);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)Debris_vtable;
        *(u32 *)((u8 *)t0 + 0x6c) = 0;
        *(u32 *)((u8 *)t0 + 0x70) = 0;
        *(u8 *)(t0 + 0x74) = 0;
        *(u32 *)(t0 + 0xc4) = 0;
    }
    return t0;
}

s32 LevelProperties_Create(void) {
    s32 t0 = (s32)_Znwm(0x60);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)LevelProperties_vtable;
    }
    return t0;
}

s32 TriggerLocator_Create(void) {
    s32 t0 = (s32)_Znwm(0x54);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)TriggerLocator_vtable;
    }
    return t0;
}

s32 Gate_Create(void) {
    s32 t0 = (s32)_Znwm(0x68);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)Gate_vtable;
    }
    return t0;
}

s32 Trap_Create(void) {
    s32 t0 = (s32)_Znwm(0x158);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)Trap_vtable;
        *(u32 *)((u8 *)t0 + 0x6c) = 0;
        *(u32 *)((u8 *)t0 + 0x70) = 0;
        *(u8 *)(t0 + 0x74) = 0;
        *(u32 *)(t0 + 0xc4) = 0;
    }
    return t0;
}

s32 JumpLauncher_Create(void) {
    s32 t0 = (s32)_Znwm(0x84);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)JumpLauncher_vtable;
        *(u32 *)((u8 *)t0 + 0x50) = -1;
    }
    return t0;
}

s32 JumpTarget_Create(void) {
    s32 t0 = (s32)_Znwm(0x50);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)JumpTarget_vtable;
    }
    return t0;
}

s32 Collectible_Create(void) {
    s32 t0 = (s32)_Znwm(0x70);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)Collectible_vtable;
    }
    return t0;
}

s32 MissionEndMarker_Create(void) {
    s32 t0 = (s32)_Znwm(0x84);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)MissionEndMarker_vtable;
        MinimapItem_ctor((u8 *)(t0 + 0x50));
    }
    return t0;
}

s32 Firework_Create(void) {
    s32 t0 = (s32)_Znwm(0x6c);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)Firework_vtable;
    }
    return t0;
}

s32 ASFXProp_Create(void) {
    s32 t0 = (s32)_Znwm(0x9c);
    if (t0 != 0) {
        ((s32 (*)(...))Entity_ctor)();
        *(u32 *)t0 = (u32)ASFXProp_vtable;
        *(u32 *)((u8 *)t0 + 0x50) = -1;
        *(u32 *)(t0 + 0x8c) = 0;
        *(u32 *)(t0 + 0x90) = 0;
    }
    return t0;
}

s32 Race_CountNotEliminated(Race *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < o->racerCount; i++) {
        if (gRacers[i]->isEliminated == 0) {
            n++;
        }
    }
    return n;
}

s32 Race_CountNotFinished(Race *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < o->racerCount; i++) {
        if (gRacers[i]->isFinished == 0) {
            n++;
        }
    }
    return n;
}

BOOL Race_IsBeforeStart(Race *p)
{
    switch (p->state) {
    case 0:
    case 1:
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

