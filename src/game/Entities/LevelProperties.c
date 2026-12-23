#include <nitro/types.h>
#include "game/Entities/LevelProperties.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "game/Entities/Lights.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"

#pragma thumb on
void LevelProperties_Init(LevelProperties *p) {
    Entity_Init((Entity *)p);
    p->fogColour = 0x7c1f;
    p->backgroundColour = 0x7c1f;
    p->fogOffset = 0x7d00;
    p->fogSlope = 4;
    p->fogEnabled = 1;
}

void LevelProperties_SetColourProperty(LevelProperties *p, UnkHash h, u16 v) {
    if (h.v == ((UnkHash *)&kLevelPropBackgroundColour)[4].v) {
        p->fogColour = v;
    } else if (h.v == ((UnkHash *)&kLevelPropBackgroundColour)[0].v) {
        p->backgroundColour = v;
    }
}

void LevelProperties_SetIntProperty(LevelProperties *p, UnkHash h, u32 v) {
    if (h.v == ((UnkHash *)&kLevelPropBackgroundColour)[3].v) {
        p->fogOffset = v;
    } else if (h.v == ((UnkHash *)&kLevelPropBackgroundColour)[2].v) {
        p->fogSlope = v;
    }
}

void LevelProperties_SetBoolProperty(LevelProperties *o, UnkHash_02017c6c h, u8 v)
{
    if (h.v == kLevelPropBackgroundColour.count) {
        o->fogEnabled = v;
    }
}

s32 LevelProperties_PostInit(u8 *p0) {
    Track_AddFogArea((Track *)*(u32 *)((u8 *)&gTrack), (Vec_02033d10 *)((u8 *)p0 + 0x4), *(u16 *)((u8 *)p0 + 0x5e), *(u8 *)((u8 *)p0 + 0x5c), *(u16 *)((u8 *)p0 + 0x50), *(u32 *)((u8 *)p0 + 0x54), *(u32 *)((u8 *)p0 + 0x58));
    return 0;
}

void LevelProperties_Update(void) {
}

void LevelProperties_GetTypeHash(NameHash *out) {
    if (!(sLevelPropertiesTypeHashGuard & 1)) {
        (*(NameHash *)&sLevelPropertiesTypeHash).hash = NameHash_FromString(&(*(NameHash *)&sLevelPropertiesTypeHash), data_021043e8);
        sLevelPropertiesTypeHashGuard |= 1;
    }
    *out = (*(NameHash *)&sLevelPropertiesTypeHash);
}

s32 LevelProperties_dtor(s32 p0) {
    ((s32 (*)())Entity_dtorBase)();
    return (s32)p0;
}

s32 _ZdlPv();

s32 LevelProperties_deletingDtor(s32 p0) {
    ((s32 (*)())Entity_dtorBase)();
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

