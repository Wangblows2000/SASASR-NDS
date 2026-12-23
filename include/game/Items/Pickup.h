#ifndef GAME_ITEMS_PICKUP_H
#define GAME_ITEMS_PICKUP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Entity Entity;
typedef struct Model Model;
typedef union MtxFx33 MtxFx33;
typedef struct NameHash NameHash;
typedef struct Obj_02018e30 Obj_02018e30;
typedef struct Obj_02019090 Obj_02019090;
typedef struct Pickup Pickup;
typedef struct PickupTuning PickupTuning;
typedef struct RaceParams RaceParams;
typedef struct Racer Racer;
typedef struct Random Random;
typedef struct UnkObj_02018d60 UnkObj_02018d60;
typedef struct UnkObj_02018dc4 UnkObj_02018dc4;
typedef struct UnkStruct_02018aa8 UnkStruct_02018aa8;
typedef struct UnkStruct_02018d60 UnkStruct_02018d60;
typedef struct UnkStruct_02018dc4 UnkStruct_02018dc4;
typedef struct UnkSub4c_02018aa8 UnkSub4c_02018aa8;
typedef struct UnkVec_02018aa8 UnkVec_02018aa8;
typedef struct VecFx32 VecFx32;

typedef enum PickupKind {
    PICKUP_NONE = 0,
    PICKUP_BOOST = 1,
    PICKUP_TRIPLE_BOOST = 2,
    PICKUP_SHIELD = 3,
    PICKUP_SUPER_HORN = 4,
    PICKUP_BULLET = 5,
    PICKUP_TRIPLE_BULLET = 6,
    PICKUP_ROCKET = 7,
    PICKUP_TRIPLE_ROCKET = 8,
    PICKUP_GIANT_ROCKET = 9,
    PICKUP_FLIP_ROCKET = 10,
    PICKUP_MORTAR = 11,
    PICKUP_TRIPLE_MORTAR = 12,
    PICKUP_MINE = 13,
    PICKUP_TRIPLE_MINE = 14,
    PICKUP_SMOKE_BOMB = 15,
    PICKUP_ALL_STAR = 18,
    PICKUP_DETONATE_GIANT_ROCKET = 19,
    PICKUP_ALL_STAR_MOVE_FIRST = 20,
    PICKUP_ALL_STAR_MOVE_LAST = 32
} PickupKind;

struct Pickup {
    /* 000 */ Entity base;
    /* 050 */ MtxFx33 baseRotation;
    /* 074 */ VecFx32 basePos;
    /* 080 */ s32 pathNode;
    /* 084 */ s32 respawnTimer;  /* 60 down to 0 */
    /* 088 */ u16 bobAngle;
    /* 08a */ u8 respawns;
};

struct PickupTuning {
    /* 000 */ fx32 collectedShrink;  /* 75 5.0 20.0 */
    /* 004 */ fx32 bobHeight;
    /* 008 */ fx32 height;
    /* 00c */ fx32 degToRad;
    /* 010 */ fx32 fullTurn;
    /* 014 */ fx32 two;
    /* 018 */ fx32 pi;
};

struct Random {
    /* 000 */ u64 x;
    /* 008 */ u64 mul;
    /* 010 */ u64 add;
};

struct UnkVec_02018aa8 { s32 x, y, z; };

struct UnkSub4c_02018aa8 {
    u8 pad0[0x1c];
    UnkVec_02018aa8 f1c;
    u8 pad28[0x4c - 0x28];
    u16 f4c;
    u8 pad4e[2];
    s32 f50;
};

struct UnkStruct_02018aa8 {
    u8 pad0[0x40];
    Model *f40;
    u8 pad44[0x4c - 0x44];
    UnkSub4c_02018aa8 *f4c;
    u8 pad50[0x84 - 0x50];
    s32 f84;
};

struct UnkObj_02018dc4 {
    void (**vt)(struct UnkObj_02018dc4 *);
};

struct UnkStruct_02018dc4 {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_02018dc4 *f40;
};

struct UnkObj_02018d60 {
    void (**vt)(struct UnkObj_02018d60 *);
};

struct UnkStruct_02018d60 {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_02018d60 *f40;
};

#ifdef __cplusplus
extern "C" {
#endif

extern PickupTuning sPickupTuning;
extern u8 data_021047c8[];
extern u8 Pickup_vtable[];
extern char data_02104814[];
extern u8 data_0210481c[];
extern u8 data_0210482c[];
extern char data_02104834[];
extern char data_02104840[];
extern char data_02104844[];
extern char data_0210484c[];
extern char data_0210485c[];
extern char data_02104864[];
extern char data_02104870[];
extern char data_02104878[];
extern char data_02104888[];
extern char data_02104890[];
extern char data_021048a0[];
extern char data_021048b0[];
extern char data_021048bc[];
extern char data_021048c4[];
extern char data_021048d4[];
extern char data_021048dc[];
extern char data_021048e8[];
extern u32 sPickupTypeHashGuard;
extern NameHash sPickupTypeHash;
extern u8 sPickupFrequency[18][6];
extern s32 gDebugForcedPickup;
extern RaceParams *gRaceParams;

BOOL Pickup_FiresOnPress(int id);
void Pickup_GetTopSpeedScale(fx32 *out, int id);
BOOL Pickup_IsAllStar(s32 x);
s32 Pickup_IsAllStarAttack(s32 p0);
BOOL Pickup_CanFireBackwards(int id);
BOOL Pickup_Init(UnkStruct_02018aa8 *p);
BOOL Pickup_PostInit(u8 *obj);
UnkStruct_02018d60 *Pickup_dtor(UnkStruct_02018d60 *p);
UnkStruct_02018dc4 *Pickup_deletingDtor(UnkStruct_02018dc4 *p);
BOOL Pickup_Place(Obj_02018e30 *o, const VecFx32 *pos, u8 n);
void Pickup_Update(Obj_02019090 *o);
void Pickup_Collect(Pickup *src, Racer *r);
void Pickup_GetTypeHash(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMS_PICKUP_H */
