#ifndef GAME_ENTITIES_DEBRIS_H
#define GAME_ENTITIES_DEBRIS_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"

typedef struct Debris Debris;
typedef struct Entity Entity;
typedef struct Id_0200edf8 Id_0200edf8;
typedef struct Ids_0200edf8 Ids_0200edf8;
typedef struct NameHash NameHash;

struct Debris {
    /* 000 */ Entity base;
    /* 050 */ u8 unk_50[0xf8];
    /* 148 */ u8 isDestructible;  /* property "Destructible" */
};

struct Id_0200edf8 { u32 v; };

struct Ids_0200edf8 {
    u32 f0;
    Id_0200edf8 f4;
    Id_0200edf8 f8;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Ids_0200edf8 kDebrisPropCone;
extern char data_02103e70[];
extern u8 Debris_vtable[];
extern u32 sDebrisTypeHashGuard;
extern NameHash sDebrisTypeHash;

s32 Debris_Init(void);
s32 Debris_dtor(u8 *p0);
s32 Debris_deletingDtor(u8 *p0);
s32 Debris_PostInit(void);
void Debris_SetEnumProperty(void);
void Debris_SetBoolProperty(Debris *self, Id_0200edf8 id, u8 v);
void Debris_Update(void);
void Debris_GetTypeHash(NameHash *out);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_DEBRIS_H */
