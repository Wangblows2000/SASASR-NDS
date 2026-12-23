#include <nitro/types.h>
#include "game/Entities/TriggerLocator.h"
#include "engine/Core/NameHash.h"
#include "game/AI/AiController.h"
#include "game/Entities/Entity.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Mtx33_02036458 Mtx33_02036458;

struct Mtx33_02036458 { fx32 m[9]; };

#pragma thumb on

s32 TriggerLocator_Init(u8 *p0) {
    Entity_Init((Entity *)p0);
    return 1;
}

void TriggerLocator_SetEnumProperty(TriggerLocator *p, Hash_020363ac a, Hash_020363ac b)
{
    if (a.v != kTriggerHashEffect.v)
        return;
    if (b.v == kTriggerHashStickyTrack.v) {
        p->effect = 0;
    } else if (b.v == kTriggerHashGreenZone.v) {
        p->effect = 1;
    } else if (b.v == kTriggerHashYellowZone.v) {
        p->effect = 2;
    } else if (b.v == kTriggerHashRedZone.v) {
        p->effect = 3;
    } else if (b.v == kTriggerHashNoZone.v) {
        p->effect = 6;
    } else if (b.v == kTriggerHashOrderedZone.v) {
        p->effect = 5;
    } else if (b.v == kTriggerHashRandomZone.v) {
        p->effect = 4;
    } else if (b.v == kTriggerHashP1Start.v) {
        p->effect = 7;
    } else if (b.v == kTriggerHashP2Start.v) {
        p->effect = 8;
    } else if (b.v == kTriggerHashP3Start.v) {
        p->effect = 9;
    } else if (b.v == kTriggerHashP4Start.v) {
        p->effect = 10;
    }
}

int TriggerLocator_PostInit(TriggerLocator *o)
{
    int i = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)&o->base.position);

    if (o->effect == 0) {
        gTrack->path->nodes[i].flags |= 4;
    } else if (o->effect == 1) {
        gTrack->path->nodes[i].zone = 1;
    } else if (o->effect == 2) {
        gTrack->path->nodes[i].zone = 2;
    } else if (o->effect == 3) {
        gTrack->path->nodes[i].zone = 3;
    } else if (o->effect == 5) {
        gTrack->path->nodes[i].zone = 5;
    } else if (o->effect == 4) {
        gTrack->path->nodes[i].zone = 4;
    } else if (o->effect == 6) {
        gTrack->path->nodes[i].zone = 6;
    } else if (o->effect == 7) {
        Race *h = gRace;
        h->startPositions[0].x = o->base.position.x;
        h->startPositions[0].y = o->base.position.y;
        h->startPositions[0].z = o->base.position.z;
        ((Mtx33_02036458 *)&h->startRotations)[0] = (*(Mtx33_02036458 *)&o->base.rotation);
        h->hasStartPositions = 1;
    } else if (o->effect == 8) {
        Race *h = gRace;
        h->startPositions[1].x = o->base.position.x;
        h->startPositions[1].y = o->base.position.y;
        h->startPositions[1].z = o->base.position.z;
        ((Mtx33_02036458 *)&h->startRotations)[1] = (*(Mtx33_02036458 *)&o->base.rotation);
        h->hasStartPositions = 1;
    } else if (o->effect == 9) {
        Race *h = gRace;
        h->startPositions[2].x = o->base.position.x;
        h->startPositions[2].y = o->base.position.y;
        h->startPositions[2].z = o->base.position.z;
        ((Mtx33_02036458 *)&h->startRotations)[2] = (*(Mtx33_02036458 *)&o->base.rotation);
        h->hasStartPositions = 1;
    } else if (o->effect == 10) {
        Race *h = gRace;
        h->startPositions[3].x = o->base.position.x;
        h->startPositions[3].y = o->base.position.y;
        h->startPositions[3].z = o->base.position.z;
        ((Mtx33_02036458 *)&h->startRotations)[3] = (*(Mtx33_02036458 *)&o->base.rotation);
        h->hasStartPositions = 1;
    }
    return 0;
}

void TriggerLocator_Update(void) {
}

void TriggerLocator_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sTriggerLocatorTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(((u8 *)&sTriggerLocatorTypeHash), data_021077f0);
        *(u32 *)((u8 *)&sTriggerLocatorTypeHash) = t0;
        *(u32 *)sTriggerLocatorTypeHashGuard = (*(u32 *)sTriggerLocatorTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)((u8 *)&sTriggerLocatorTypeHash);
}

s32 TriggerLocator_dtor(s32 p0) {
    Entity_dtorBase((u8 *)p0);
    return (s32)p0;
}

s32 _ZdlPv();

s32 TriggerLocator_deletingDtor(s32 p0) {
    Entity_dtorBase((u8 *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

