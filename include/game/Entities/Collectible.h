#ifndef GAME_ENTITIES_COLLECTIBLE_H
#define GAME_ENTITIES_COLLECTIBLE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Collectible Collectible;
typedef struct Entity Entity;
typedef struct Model Model;
typedef struct Model_0200ea3c Model_0200ea3c;
typedef struct NameHash NameHash;
typedef struct Obj_0200ea3c Obj_0200ea3c;
typedef struct Statics_020ea7a4 Statics_020ea7a4;
typedef struct UnkObj_0200e804 UnkObj_0200e804;
typedef struct UnkObj_0200e97c UnkObj_0200e97c;
typedef struct UnkObj_0200e9a0 UnkObj_0200e9a0;
typedef struct UnkObj_0200e9ec UnkObj_0200e9ec;
typedef struct UnkStruct_0200e9a0 UnkStruct_0200e9a0;
typedef struct UnkStruct_0200e9ec UnkStruct_0200e9ec;
typedef struct UnkStruct_0200eba8 UnkStruct_0200eba8;
typedef struct VecFx32 VecFx32;

struct Collectible {
    /* 000 */ Entity base;
    /* 050 */ u32 pickupCue;  /* StringKey of RING_PU, COIN_PU, CAN_PU, BANANA_PU or FRUIT_PU */
    /* 054 */ u16 bobAngle;
    /* 056 */ u8 pad_56[0x2];
    /* 058 */ VecFx32 basePosition;
    /* 064 */ VecFx32 bobVector;  /* road normal * 12.0 */
};

struct Statics_020ea7a4 {
    fx32 pi, unk04, unk08, degToRad, full, two;
};

struct UnkObj_0200e804 {
    u8 pad0[0x34];
    VecFx32 scale;
    Model *f40;
    u8 pad44[0xc];
    u32 f50;
    u16 f54;
};

struct Model_0200ea3c {
    u8 pad0[4];
    u8 f4;
};

struct Obj_0200ea3c {
    u8 pad0[4];
    VecFx32 pos;
    u8 pad10[0x40 - 0x10];
    Model_0200ea3c *f40;
    u8 pad44[0xc];
    u32 f50;
    u16 f54;
    u8 pad56[2];
    VecFx32 base;
    VecFx32 amp;
};

struct UnkObj_0200e9ec {
    void (**vt)(struct UnkObj_0200e9ec *);
};

struct UnkStruct_0200e9ec {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0200e9ec *f40;
};

struct UnkObj_0200e9a0 {
    void (**vt)(struct UnkObj_0200e9a0 *);
};

struct UnkStruct_0200e9a0 {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0200e9a0 *f40;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ea7a4 kCollectibleTuning;
extern char data_02103dcc[];
extern u8 Collectible_vtable[];
extern char data_02103e24[];
extern char data_02103e2c[];
extern char data_02103e34[];
extern char data_02103e3c[];
extern char data_02103e40[];
extern char data_02103e48[];
extern char data_02103e50[];
extern u32 sCollectibleCount;
extern NameHash sCollectibleTypeHash;
extern u32 sCollectibleTypeHashGuard;

BOOL Collectible_Init(UnkObj_0200e804 *o);
s32 Collectible_PostInit(UnkObj_0200e97c *p);
void GameMode_OnCollectibleCreated(void);
UnkStruct_0200e9a0 *Collectible_dtor(UnkStruct_0200e9a0 *p);
UnkStruct_0200e9ec *Collectible_deletingDtor(UnkStruct_0200e9ec *p);
void Collectible_Update(Obj_0200ea3c *o);
void GameMode_OnCollectibleCollected(void);
void Collectible_RespawnAt(u8 *p0, u8 *p1);
void Collectible_PlaceAboveTrack(UnkStruct_0200eba8 *self);
void Collectible_GetTypeHash(NameHash *out);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_COLLECTIBLE_H */
