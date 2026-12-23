#include <nitro/types.h>
#include "game/Entities/BoostPad.h"
#include "engine/Core/NameHash.h"
#include "engine/Model/AnimState.h"
#include "engine/Model/Model.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

#define MAX_0200e708(a, b) ((a) >= (b) ? (a) : (b))
#define ABS_0200e708(a) ((a) < 0 ? -(a) : (a))

static inline fx32 Abs_0200e708(fx32 v) {
    return v < 0 ? -v : v;
}

void BoostPad_Update(BoostPad *s) {
    s32 i;
    Racer *r;
    fx32 dx;
    fx32 dy;
    fx32 dz;
    u32 v;
    if (s->cooldown != 0) {
        s->cooldown--;
    }
    if (s->ownsTexAnim) {
        Model_UpdateAnims(s->base.model);
        TexAnimState_Apply(s->base.model->texAnim, s->base.model);
    }
    if (s->cooldown == 0) {
        for (i = 0; i < gRace->racerCount; i++) {
            r = gRacers[i];
            dx = Abs_0200e708(r->base.pos.x - s->base.position.x);
            dy = Abs_0200e708(r->base.pos.y - s->base.position.y);
            dz = Abs_0200e708(r->base.pos.z - s->base.position.z);
            if (MAX_0200e708(dx, MAX_0200e708(dy, dz)) < 0x2d000) {
                v = 0x800;
                Racer_StartBoost((u8 *)r, &v);
                s->cooldown = 10;
            }
        }
    }
}

void Entity_SetStringProperty(void) {
}

void Entity_SetBoolProperty(void) {
}

void Entity_SetEnumProperty(void) {
}

void Entity_SetColourProperty(void) {
}

void Entity_SetVectorProperty(void) {
}

void Entity_SetFixedProperty(void) {
}

void Entity_SetIntProperty(void) {
}

void Entity_Draw(void) {
}

void BoostPad_GetTypeHash(NameHash *out) {
    if (!(sBoostPadTypeHashGuard & 1)) {
        sBoostPadTypeHash.hash = NameHash_FromString(&sBoostPadTypeHash, data_02103d3c);
        sBoostPadTypeHashGuard |= 1;
    }
    *out = sBoostPadTypeHash;
}

#pragma thumb reset

