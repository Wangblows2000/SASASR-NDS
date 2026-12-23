#ifndef GAME_ITEMS_PROJECTILE_H
#define GAME_ITEMS_PROJECTILE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AssetCache AssetCache;
typedef struct Data_0201f070 Data_0201f070;
typedef struct Entity Entity;
typedef struct Fx_0201d110_Projectile_Launch Fx_0201d110_Projectile_Launch;
typedef struct Fx_0201d894 Fx_0201d894;
typedef struct Fx_0201f070 Fx_0201f070;
typedef struct Minimap Minimap;
typedef struct NameHash NameHash;
typedef struct Owner_0201d110 Owner_0201d110;
typedef struct Projectile Projectile;
typedef struct ProjectilePool ProjectilePool;
typedef struct ProjectileType ProjectileType;
typedef struct Racer Racer;
typedef struct Trail Trail;
typedef struct UnkClass_Unit1f UnkClass_Unit1f;
typedef struct UnkEnt_0201f3f4 UnkEnt_0201f3f4;
typedef struct UnkObj_0201cccc_Projectile_InitModel UnkObj_0201cccc_Projectile_InitModel;
typedef struct UnkStruct_0201cc14 UnkStruct_0201cc14;
typedef struct UnkStruct_0201cc14_Projectile_deletingDtor UnkStruct_0201cc14_Projectile_deletingDtor;
typedef struct UnkStruct_0201cec4 UnkStruct_0201cec4;
typedef struct UnkStruct_0201cec4_sub UnkStruct_0201cec4_sub;
typedef struct UnkStruct_0201cf58_Projectile_InitMotion UnkStruct_0201cf58_Projectile_InitMotion;
typedef struct UnkStruct_0201e234_Projectile_UpdateDropped UnkStruct_0201e234_Projectile_UpdateDropped;
typedef struct UnkStruct_0201ec14 UnkStruct_0201ec14;
typedef struct UnkStruct_0201eed4_Projectile_HitRacer UnkStruct_0201eed4_Projectile_HitRacer;
typedef struct UnkStruct_0201f328_a UnkStruct_0201f328_a;
typedef struct UnkStruct_Mgr1f_ProjectilePool_Fire UnkStruct_Mgr1f_ProjectilePool_Fire;
typedef struct UnkStruct_Mgr1f_ProjectilePool_ctor UnkStruct_Mgr1f_ProjectilePool_ctor;
typedef struct UnkVec_0201ec14 UnkVec_0201ec14;
typedef struct VecFx32 VecFx32;
typedef struct Vec_0201d110 Vec_0201d110;
typedef struct W121Fx W121Fx;
typedef struct W121Mtx W121Mtx;
typedef struct W121Obj50 W121Obj50;
typedef struct W121Obj58 W121Obj58;

typedef enum ProjectileMotion {
    MOTION_EFFECT = 0,
    MOTION_DROPPED = 1,
    MOTION_LOBBED = 2,
    MOTION_BULLET = 3,
    MOTION_HOMING = 4,
    MOTION_ATTACHED = 5
} ProjectileMotion;

typedef enum ProjectileKind {
    PROJECTILE_HIT_EFFECT = 34,
    PROJECTILE_EXPLOSION = 35,
    PROJECTILE_BIG_EXPLOSION = 36
} ProjectileKind;

struct Projectile {
    /* 000 */ Entity base;
    /* 050 */ Entity *owner;  /* Racer, or a Projectile for explosion effects */
    /* 054 */ Racer *target;
    /* 058 */ void *textureAnim;
    /* 05c */ s32 animFrame;
    /* 060 */ fx32 animSpeed;
    /* 064 */ void *anim;  /* 5c..68 is the block given to the model's animation player; same as textureAnim */
    /* 068 */ u8 unk_68;  /* 1 */
    /* 069 */ u8 pad_69[0x3];
    /* 06c */ Trail *trail;
    /* 070 */ u8 unk_70[20];
    /* 084 */ fx32 speed;
    /* 088 */ fx32 fallSpeed;
    /* 08c */ fx32 gravity;
    /* 090 */ s32 motion;  /* ProjectileMotion */
    /* 094 */ s32 ownerImmuneTimer;  /* 0x78 */
    /* 098 */ s32 lifeTimer;
    /* 09c */ s32 pathNode;
    /* 0a0 */ s32 kind;
    /* 0a4 */ fx32 hitRadius;
    /* 0a8 */ fx32 blastRadius;
    /* 0ac */ s32 wobbleRate;
    /* 0b0 */ VecFx32 up;
    /* 0bc */ VecFx32 direction;
    /* 0c8 */ u8 isAlternateFire;  /* set for a full triple volley and a shot to the rear; no reader found */
    /* 0c9 */ u8 pad_c9[0x3];
    /* 0cc */ s32 bounceCooldown;
    /* 0d0 */ s32 animTime;  /* 1 none */
    /* 0d4 */ s32 animDelay;
    /* 0d8 */ s32 holdTimer;  /* dropped kinds: 10, smoke bomb 20 */
    /* 0dc */ u8 firedBackwards;
    /* 0dd */ u8 trackHits;  /* report hits to the owner's shotHits */
    /* 0de */ u8 shotSlot;
};

struct ProjectilePool {
    /* 000 */ Projectile *projectiles[12];
    /* 030 */ void *textureAnims[21];
};

struct ProjectileType {
    /* 000 */ s32 kind;
    /* 004 */ s32 model;  /* missile, mine, rainbow, shorn, mrocket, bullet, sandbag, bang01, bang02, allstarbullet, topsy, mortar, shockwave, shockwave2 */
    /* 008 */ fx32 scale;
    /* 00c */ s32 trailLength;
    /* 010 */ s32 motion;  /* ProjectileMotion */
    /* 014 */ s32 lifeFrames;
    /* 018 */ s32 animDelay;
    /* 01c */ fx32 hitRadius;
    /* 020 */ fx32 blastRadius;  /* raw 1 = hits a single racer */
    /* 024 */ NameHash textureAnim;  /* 1 none */
};

struct UnkStruct_0201f328_a { u8 pad0[0xc58]; u8 bc58; };

struct UnkEnt_0201f3f4 { u8 pad0[0x49]; u8 f49; };

struct Data_0201f070 {
    u8 pad[0xc];
    s32 fc;
    s32 f10;
};

struct UnkStruct_0201cec4_sub { u8 pad0[4]; u8 b4; u8 pad5[0x1a0 - 5]; s32 f1a0; };

struct UnkStruct_0201cec4 {
    u8 pad0[0x40];
    void *f40;
    u8 pad44[0x14];
    void *f58;
    u8 f5c[0x10];
    UnkStruct_0201cec4_sub *f6c;
    u8 b70;
    u8 pad71[0xa0 - 0x71];
    s32 fa0;
    u8 pada4[0xd0 - 0xa4];
    s32 fd0;
};

struct W121Mtx {
    VecFx32 r[3];
};

struct W121Obj50 {
    u8 pad0[4];
    VecFx32 f4;
    W121Mtx f10;
    u8 pad34[0x938 - 0x34];
    s32 f938;
};

struct W121Obj58 {
    u8 pad0[0xc];
    struct {
        u8 pad0[4];
        s32 f4;
    } *fc;
};

struct UnkVec_0201ec14 { fx32 x, y, z; };

struct UnkStruct_0201ec14 {
    u8 pad0[4];
    UnkVec_0201ec14 pos;
    u8 pad10[0x9c - 0x10];
    s32 f9c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s16 data_020fe638[];
extern Data_0201f070 sProjectileTuning;
extern s32 kProjectileRacerTypeHash[];
extern s32 kDegToRad_Projectile[];
extern u8 data_02104ab0[];
extern u8 Projectile_vtable[];
extern ProjectileType sProjectileTypes[];
extern char data_02104e48[];
extern char data_02104e54[];
extern char data_02104e5c[];
extern char data_02104e64[];
extern char data_02104e6c[];
extern char data_02104e74[];
extern char data_02104e7c[];
extern char data_02104e84[];
extern char data_02104e8c[];
extern char data_02104e9c[];
extern char data_02104ea4[];
extern char data_02104eac[];
extern char data_02104ebc[];
extern char data_02104ec4[];
extern char data_02104ecc[];
extern char data_02104ed8[];
extern char data_02104ee4[];
extern char data_02104ef0[];
extern const char data_02104efc[];
extern const char data_02104f04[];
extern const char data_02104f10[];
extern const char data_02104f20[];
extern const char data_02104f30[];
extern AssetCache *gAssetCache;
extern Minimap *gMinimap;
extern u8 sProjectileTypeHash[];
extern u8 sProjectileTypeHashGuard[];
extern u8 *data_027e0068;

BOOL Projectile_Init(Projectile *o);
UnkStruct_0201cc14 *Projectile_dtor(UnkStruct_0201cc14 *p);
UnkStruct_0201cc14_Projectile_deletingDtor *Projectile_deletingDtor(UnkStruct_0201cc14_Projectile_deletingDtor *p);
void Projectile_InitModel(UnkObj_0201cccc_Projectile_InitModel *o);
void Projectile_SetVisible(UnkStruct_0201cec4 *p, int v);
void Projectile_InitMotion(UnkStruct_0201cf58_Projectile_InitMotion *o);
void Projectile_Launch(Fx_0201d110_Projectile_Launch *o, Owner_0201d110 *owner, s32 type, s32 angle, s32 a4, u8 a5, u8 a6, const Vec_0201d110 *a7);
void Projectile_Update(Fx_0201d894 *o);
void Projectile_UpdateBullet(W121Fx *o);
void Projectile_UpdateDropped(UnkStruct_0201e234_Projectile_UpdateDropped *o);
void Projectile_UpdateHoming(W121Fx *o);
void Projectile_UpdatePathNode(UnkStruct_0201ec14 *p);
void Projectile_Explode(Projectile *o, BOOL flag);
void Projectile_HitRacer(UnkStruct_0201eed4_Projectile_HitRacer *o, u8 *r);
s32 GameMode_OnProjectileHit(void);
void Projectile_CheckHits(Fx_0201f070 *o, s32 a1);
UnkStruct_Mgr1f_ProjectilePool_ctor *ProjectilePool_ctor(UnkStruct_Mgr1f_ProjectilePool_ctor *p);
ProjectilePool *ProjectilePool_dtor(ProjectilePool *p);
UnkClass_Unit1f *ProjectilePool_Fire(UnkStruct_Mgr1f_ProjectilePool_Fire *p, UnkStruct_0201f328_a *a, int type, int x, u32 s0, u8 s1, u32 s3);
void ProjectilePool_AdvanceProjectile(void *p, UnkClass_Unit1f *u, int n);
UnkEnt_0201f3f4 *ProjectilePool_GetActive(UnkEnt_0201f3f4 **tab, s32 i);
void Projectile_GetTypeHash(u8 *p0);
void __sinit_Projectile_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMS_PROJECTILE_H */
