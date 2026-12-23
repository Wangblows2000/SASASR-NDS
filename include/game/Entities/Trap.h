#ifndef GAME_ENTITIES_TRAP_H
#define GAME_ENTITIES_TRAP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/RenderList.h"
#include "game/Entities/Entity.h"
#include "game/Items/Pickup.h"
#include "game/Physics/Vehicle.h"
#include "game/Race/Race.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Blk_020353c0 Blk_020353c0;
typedef struct Drawable Drawable;
typedef struct Entity Entity;
typedef struct Hash_02034a88 Hash_02034a88;
typedef struct Key_0203485c Key_0203485c;
typedef struct Kind_02034a88 Kind_02034a88;
typedef struct ModelAnim ModelAnim;
typedef union MtxFx33 MtxFx33;
typedef struct Mtx_0203504c Mtx_0203504c;
typedef struct Obj_02034a88_Trap_PostInit Obj_02034a88_Trap_PostInit;
typedef struct Obj_0203504c Obj_0203504c;
typedef struct Obj_020353c0_Trap_Destroy Obj_020353c0_Trap_Destroy;
typedef struct Obj_02035a50_Trap_UpdateEnemy Obj_02035a50_Trap_UpdateEnemy;
typedef struct Obj_02035e74 Obj_02035e74;
typedef struct Obj_02036000 Obj_02036000;
typedef struct Prop Prop;
typedef struct Random Random;
typedef struct SndKey_02036000 SndKey_02036000;
typedef struct Snd_02035a50 Snd_02035a50;
typedef struct Snd_02036000 Snd_02036000;
typedef struct Src_020353c0 Src_020353c0;
typedef struct Sub40_02035e74 Sub40_02035e74;
typedef struct Sub40_02036000 Sub40_02036000;
typedef struct TrackRay TrackRay;
typedef struct Trap Trap;
typedef struct TrapSounds TrapSounds;
typedef struct TutorialHud TutorialHud;
typedef struct UnkArg_020362ec_Trap_OnProjectileHit UnkArg_020362ec_Trap_OnProjectileHit;
typedef struct UnkStruct_02034748_Trap_dtor UnkStruct_02034748_Trap_dtor;
typedef struct UnkStruct_020347d0_Trap_deletingDtor UnkStruct_020347d0_Trap_deletingDtor;
typedef struct VecFx32 VecFx32;
typedef struct Vec_02035e74 Vec_02035e74;

struct Trap {
    /* 000 */ Entity base;
    /* 050 */ TrackRay groundRay;  /* cast down, length 50.0 */
    /* 0c8 */ fx32 radius;
    /* 0cc */ VecFx32 homePosition;
    /* 0d8 */ MtxFx33 homeRotation;
    /* 0fc */ VecFx32 direction;
    /* 108 */ fx32 speed;  /* units per frame; for an obstacle +1.0 or -1.0, the direction of the swing */
    /* 10c */ s32 timer;  /* +10c frames to the next change; an obstacle turns back every 220 */
    /* 110 */ fx32 angle;
    /* 114 */ fx32 targetAngle;
    /* 118 */ fx32 turnSpeed;
    /* 11c */ u8 forceRayQuery;
    /* 11d */ u8 pad_11d[0x3];
    /* 120 */ s32 enemyState;  /* TrapEnemyState */
    /* 124 */ s32 unk_124;  /* +124 -1 */
    /* 128 */ s32 shotCooldown;  /* 300 */
    /* 12c */ s32 popupDelay;  /* 200 */
    /* 130 */ fx32 height;
    /* 134 */ fx32 verticalSpeed;
    /* 138 */ s32 type;  /* TrapType, property "Type" */
    /* 13c */ s32 kind;  /* TrapKind, property "GimmickType" */
    /* 140 */ ModelAnim *idleAnim;  /* ; attack is the walk of an enemy and the jump of the robot */
    /* 144 */ ModelAnim *attackAnim;
    /* 148 */ ModelAnim *destroyedAnim;
    /* 14c */ Prop *explosion;  /* "eggexp" or "splat" */
    /* 150 */ u8 canHit;
    /* 151 */ u8 destroyed;
    /* 152 */ u8 racerInside;
    /* 153 */ u8 pad_153[0x1];
    /* 154 */ s32 respawnFrames;  /* 360 */
};

struct TutorialHud {
    /* 000 */ Drawable base;
    /* 010 */ void *uiPackage;
};

struct Vec_02035e74 { s32 x, y, z; };

struct Sub40_02035e74 {
    u8 pad0[0x10];
    void *f10;
};

struct Obj_02035e74 {
    u8 pad0[4];
    Vec_02035e74 pos;
    u8 pad10[0x40 - 0x10];
    Sub40_02035e74 *f40;
    u8 pad44[0xcc - 0x44];
    Vec_02035e74 tgt;
    u8 padd8[0xfc - 0xd8];
    Vec_02035e74 dir;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    s32 f118;
    u8 pad11c[4];
    s32 f120;
    u8 pad124[0x140 - 0x124];
    s32 f140;
};

struct Blk_020353c0 {
    u32 w[9];
};

struct Src_020353c0 {
    u8 pad0[4];
    VecFx32 pos;
    Blk_020353c0 blk;
    u8 pad34[0x834 - 0x34];
    s32 f834;
    u8 pad838[0x83c - 0x838];
    s32 f83c;
};

struct Mtx_0203504c { fx32 m[9]; };

struct Obj_0203504c {
    u8 pad0[4];
    VecFx32 pos;
    union { VecFx32 rows[3]; Mtx_0203504c m; };
    u8 pad34[0x138 - 0x34];
    s32 f138;
    s32 f13c;
};

struct Hash_02034a88 {
    u32 v;
};

struct Kind_02034a88 {
    Hash_02034a88 a;
    Hash_02034a88 b;
    Hash_02034a88 c;
    Hash_02034a88 d;
};

struct Key_0203485c { u32 v; };

struct Snd_02035a50 { u32 id; u8 pad[0x18]; };

struct Snd_02036000 {
    u32 k0;
    u32 k1;
    u8 pad8[0x1c - 8];
};

struct SndKey_02036000 {
    u32 k;
    u8 pad4[0x1c - 4];
};

struct Sub40_02036000 {
    u8 pad0[0x10];
    void *f10;
};

struct Obj_02036000 {
    u8 pad0[0x40];
    Sub40_02036000 *f40;
    u8 pad44[0x12c - 0x44];
    s32 f12c;
    fx32 f130;
    fx32 f134;
    u8 pad138[4];
    s32 f13c;
    u8 pad140[4];
    s32 f144;
    u8 pad148[0x150 - 0x148];
    u8 f150;
};

#ifdef __cplusplus
extern "C" {
#endif

extern TrapSounds kTrapSounds[];
extern Snd_02035a50 data_020ec51c[];
extern Snd_02035a50 data_020ec520[];
extern Snd_02035a50 data_020ec524[];
extern Snd_02036000 data_020ec528[];
extern SndKey_02036000 data_020ec52c[];
extern u8 data_02104aa8[];
extern u8 data_02106008[];
extern s32 data_021071ac[];
extern s32 kTrapHashPolice[];
extern s32 kTrapHashZombie1[];
extern s32 kTrapHashRudie[];
extern s32 kTrapHashPopup[];
extern s32 kTrapHashType[];
extern s32 kTrapHashObstacle[];
extern s32 kTrapHashPot2[];
extern s32 kTrapHashPot[];
extern s32 kTrapHashEnemy[];
extern s32 kTrapHashSentryGun[];
extern s32 kTrapHashZombie2[];
extern s32 kTrapHashRobot[];
extern s32 kTrapHashRightFlipper[];
extern s32 kTrapHashLeftFlipper[];
extern s32 kTrapHashSpring[];
extern s32 kTrapHashBumper[];
extern s32 kTrapHashChopperFish[];
extern s32 kTrapHashCrab[];
extern s32 kTrapHashCrow[];
extern s32 kTrapHashEgg[];
extern s32 kTrapHashGimmickType[];
extern s32 kTrapHashMonkeyBall;
extern s32 kTrapHashBanana;
extern s32 kTrapHashBalloon2;
extern s32 kTrapHashBalloon;
extern s32 kPi_Trap;
extern s32 kTrapHashSpeaker2;
extern s32 k360_Trap;
extern s32 kTrapHashSpeaker;
extern u8 Trap_vtable[];
extern Kind_02034a88 kTrapAssets[];
extern s32 data_02107354[];
extern s32 data_02107358[];
extern s32 data_0210735c[];
extern s32 data_02107364[];
extern s32 data_02107368[];
extern s32 data_0210736c[];
extern s32 data_02107374[];
extern s32 data_02107378[];
extern s32 data_0210737c[];
extern s32 data_02107384[];
extern s32 data_02107388[];
extern s32 data_02107394[];
extern s32 data_02107398[];
extern s32 data_021073a4[];
extern s32 data_021073a8[];
extern s32 data_021073b4[];
extern s32 data_021073b8[];
extern s32 data_021073c0[];
extern s32 data_021073c4[];
extern s32 data_021073c8[];
extern s32 data_021073cc[];
extern s32 data_021073d4[];
extern s32 data_021073d8[];
extern s32 data_021073e4[];
extern s32 data_021073e8[];
extern s32 data_021073ec[];
extern s32 data_021073f4[];
extern s32 data_02107404[];
extern s32 data_02107414[];
extern s32 data_02107424[];
extern s32 data_02107428[];
extern s32 data_02107434[];
extern s32 data_02107438[];
extern s32 data_02107440[];
extern s32 data_02107444[];
extern s32 data_02107448[];
extern s32 data_02107454[];
extern s32 data_02107458[];
extern s32 data_02107464[];
extern s32 data_02107468[];
extern s32 data_0210746c[];
extern char data_021074a0[];
extern char data_021074a8[];
extern char data_021074b8[];
extern char data_021074c0[];
extern const char data_021074d0[];
extern const char data_021074d8[];
extern const char data_021074e0[];
extern const char data_021074e8[];
extern const char data_021074f4[];
extern const char data_02107500[];
extern const char data_0210750c[];
extern const char data_0210751c[];
extern const char data_02107528[];
extern const char data_02107534[];
extern const char data_02107544[];
extern const char data_02107550[];
extern const char data_0210755c[];
extern const char data_0210756c[];
extern const char data_02107578[];
extern const char data_02107588[];
extern const char data_02107594[];
extern const char data_021075a4[];
extern const char data_021075b8[];
extern const char data_021075cc[];
extern const char data_021075e0[];
extern const char data_021075f4[];
extern const char data_02107600[];
extern const char data_0210760c[];
extern const char data_0210761c[];
extern const char data_0210762c[];
extern const char data_02107640[];
extern const char data_0210764c[];
extern const char data_02107658[];
extern const char data_0210766c[];
extern const char data_0210767c[];
extern const char data_0210768c[];
extern const char data_0210769c[];
extern const char data_021076ac[];
extern const char data_021076bc[];
extern const char data_021076cc[];
extern const char data_021076dc[];
extern const char data_021076ec[];
extern const char data_021076f8[];
extern const char data_02107708[];
extern const char data_0210771c[];
extern const char data_02107728[];
extern const char data_0210772c[];
extern const char data_02107734[];
extern const char data_0210773c[];
extern const char data_02107748[];
extern const char data_02107750[];
extern const char data_02107758[];
extern const char data_02107764[];
extern const char data_02107774[];
extern const char data_0210777c[];
extern const char data_02107788[];
extern const char data_02107790[];
extern const char data_02107798[];
extern const char data_021077a0[];
extern const char data_021077a8[];
extern const char data_021077b0[];
extern const char data_021077bc[];
extern const char data_021077c4[];
extern const char data_021077d0[];
extern const char data_021077d8[];
extern const char data_021077e4[];
extern const char data_021077e8[];
extern u8 sTrapTypeHash[];
extern u8 sTrapTypeHashGuard[];
extern u8 sRacerTypeHash[];
extern u32 sRacerTypeHashGuard;
extern Random data_0211514c;

BOOL Trap_Init(Trap *o);
UnkStruct_02034748_Trap_dtor *Trap_dtor(UnkStruct_02034748_Trap_dtor *o);
UnkStruct_020347d0_Trap_deletingDtor *Trap_deletingDtor(UnkStruct_020347d0_Trap_deletingDtor *o);
void Trap_SetEnumProperty(Trap *o, Key_0203485c a, Key_0203485c b);
BOOL Trap_PostInit(Obj_02034a88_Trap_PostInit *o);
void Trap_PlaceOnTrack(Obj_0203504c *self);
void Trap_Reset(Trap *o);
void Trap_Destroy(Obj_020353c0_Trap_Destroy *o, Src_020353c0 *src);
void Trap_Update(Trap *o);
void Trap_UpdateEnemy(Obj_02035a50_Trap_UpdateEnemy *o);
void Trap_ChooseEnemyDirection(Obj_02035e74 *o);
void Trap_UpdatePopup(Obj_02036000 *o);
void Trap_UpdateObstacle(Trap *o);
BOOL Trap_OnProjectileHit(Trap *o, UnkArg_020362ec_Trap_OnProjectileHit *a);
void Trap_GetTypeHash(u8 *p0);
void __sinit_Trap_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_TRAP_H */
