#include <nitro/types.h>
#include "game/Entities/EntityManager.h"
#include "engine/Core/NameHash.h"

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void EntityManager_RegisterType(EntityManager *s, NameHash key, u32 b, u8 c) {
    s->types[s->typeCount].name.hash = key.hash;
    s->types[s->typeCount].create = b;
    s->types[s->typeCount].isAlwaysLoaded = c;
    s->typeCount++;
}

#pragma thumb reset
