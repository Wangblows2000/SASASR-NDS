#include <nitro/types.h>
#include "game/Entities/Debris.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"

typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;

#pragma thumb on

s32 Debris_Init(u8 *p0) {
    Entity_Init((Entity *)p0);
    return 1;
}

s32 Debris_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)Debris_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    Entity_dtorBase(p0);
    return (s32)p0;
}

s32 _ZdlPv();

s32 Debris_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Debris_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    Entity_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

s32 Debris_PostInit(void) {
    return 1;
}

void Debris_SetEnumProperty(void) {
}

void Debris_SetBoolProperty(Debris *self, Id_0200edf8 id, u8 v) {
    if (id.v == kDebrisPropClampToGround.v && v) {
        RayHit hit;
        VecFx32 dir;
        dir.y = -0x1000;
        dir.x = 0;
        dir.z = 0;
        if (Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)&self->base.position, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)&hit, 0)) {
            self->base.position.x = hit.pos.x;
            self->base.position.y = hit.pos.y;
            self->base.position.z = hit.pos.z;
        }
    } else if (id.v == kDebrisPropDestructible.v) {
        self->isDestructible = v;
    }
}

void Debris_Update(void) {
}

void Debris_GetTypeHash(NameHash *out) {
    if (!(sDebrisTypeHashGuard & 1)) {
        sDebrisTypeHash.hash = NameHash_FromString(&sDebrisTypeHash, data_02103e70);
        sDebrisTypeHashGuard |= 1;
    }
    *out = sDebrisTypeHash;
}

#pragma thumb reset

