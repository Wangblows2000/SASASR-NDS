#ifndef GAME_RACER_RACERANIMATOR_H
#define GAME_RACER_RACERANIMATOR_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Racer/Racer.h"

typedef struct ModelAnim ModelAnim;
typedef struct NameHash NameHash;
typedef struct Racer Racer;
typedef struct RacerAnimator RacerAnimator;
typedef struct SharedAnimBuffers SharedAnimBuffers;
typedef struct UnkA_0202e41c UnkA_0202e41c;
typedef struct UnkE_0202e41c UnkE_0202e41c;
typedef struct UnkEnt_0202e41c UnkEnt_0202e41c;
typedef struct UnkEnt_0202fc90 UnkEnt_0202fc90;
typedef struct UnkM_0202e41c UnkM_0202e41c;
typedef struct UnkO_0202e41c UnkO_0202e41c;
typedef struct UnkOwner_0202fc90 UnkOwner_0202fc90;
typedef struct UnkRes_0202fc90 UnkRes_0202fc90;
typedef struct UnkStruct_0202f828 UnkStruct_0202f828;
typedef struct UnkStruct_0202fc90 UnkStruct_0202fc90;

typedef enum RacerAnim {
    RACER_ANIM_BOOST = 0,
    RACER_ANIM_FLIP_OUT = 1,
    RACER_ANIM_SPIN_LEFT = 2,
    RACER_ANIM_SPIN_RIGHT = 3,
    RACER_ANIM_NEGATIVE_1 = 4,
    RACER_ANIM_NEGATIVE_2 = 5,
    RACER_ANIM_NEGATIVE_3 = 6,
    RACER_ANIM_POSITIVE_1 = 7,
    RACER_ANIM_POSITIVE_2 = 8,
    RACER_ANIM_POSITIVE_3 = 9,
    RACER_ANIM_TAUNT_1 = 10,
    RACER_ANIM_TAUNT_2 = 11,
    RACER_ANIM_TAUNT_3 = 12,
    RACER_ANIM_GO = 13,
    RACER_ANIM_SPEED = 14,
    RACER_ANIM_START_IDLE = 15,
    RACER_ANIM_DANCE = 16,
    RACER_ANIM_JUMP_TAKEOFF = 17,
    RACER_ANIM_JUMP_LAND = 18,
    RACER_ANIM_TRICK = 19,
    RACER_ANIM_JUMP_CYCLE = 20,
    RACER_ANIM_ALL_STAR_ON_1 = 21,
    RACER_ANIM_ALL_STAR_ON_2 = 22,
    RACER_ANIM_ALL_STAR_OFF_1 = 23,
    RACER_ANIM_ALL_STAR_OFF_2 = 24,
    RACER_ANIM_ALL_STAR_IDLE = 25,
    RACER_ANIM_ALL_STAR_CELEBRATE = 26,
    RACER_ANIM_TURN_LEFT = 27,
    RACER_ANIM_TURN_RIGHT = 28,
    RACER_ANIM_BRAKE = 29,
    RACER_ANIM_ALL_STAR_ACTION = 30,
    RACER_ANIM_ALL_STAR_ACTION_2 = 31,
    RACER_ANIM_COUNT = 32
} RacerAnim;

struct RacerAnimator {
    /* 000 */ struct { NameHash key; ModelAnim *anim; } anims[RACER_ANIM_COUNT];
    /* 100 */ Racer *racer;
    /* 104 */ s32 priority;  /* of the current animation */
    /* 108 */ s32 current;  /* RacerAnim */
    /* 10c */ s32 base;  /* looped animation to return to */
    /* 110 */ s32 isEnabled;  /* false when the package has no STARTIDLE animation */
    /* 114 */ s32 allStarState;  /* AllStarAnimState */
    /* 118 */ u8 usesSharedBuffers;
    /* 119 */ u8 ownsSharedBuffers;
    /* 11a */ u8 isReleasePending;
    /* 11b */ u8 isDancing;
};

struct UnkStruct_0202f828 {
    u8 pad0[0x9c];
    void *f9c;
    u8 pada0[0x100 - 0xa0];
    Racer *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
};

struct UnkRes_0202fc90 { u8 pad0[0x10]; void *f10; };

struct UnkOwner_0202fc90 { u8 pad0[0x40]; UnkRes_0202fc90 *f40; };

struct UnkEnt_0202fc90 {
    s32 f0;
    void *f4;
};

struct UnkStruct_0202fc90 {
    UnkEnt_0202fc90 tab[32];
    UnkOwner_0202fc90 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
};

struct UnkE_0202e41c {
    u8 pad0[4];
    s32 f4;
    void *f8;
    u8 padc[4];
    s32 f10;
    u8 pad14[0x64 - 0x14];
    u8 b64;
    u8 pad65[0x98 - 0x65];
    u8 b98;
    u8 pad99[3];
    void *f9c;
};

struct UnkA_0202e41c {
    u8 pad0[0x10];
    UnkE_0202e41c *f10;
};

struct UnkM_0202e41c {
    u8 pad0[0x40];
    UnkA_0202e41c *f40;
    u8 pad44[0x120 - 0x44];
    u8 b120;
    u8 pad121[3];
    s32 f124;
    u8 pad128[0x83c - 0x128];
    s32 f83c;
    u8 pad840[0x8c4 - 0x840];
    s32 f8c4;
    s32 f8c8;
    s32 f8cc;
    u8 pad8d0[0xc4c - 0x8d0];
    UnkA_0202e41c *fc4c;
    u8 bc50;
    u8 bc51;
};

struct UnkEnt_0202e41c {
    s32 f0;
    void *f4;
};

struct UnkO_0202e41c {
    UnkEnt_0202e41c tab[32];
    UnkM_0202e41c *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 b118;
    u8 b119;
    u8 b11a;
    u8 b11b;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 kRacerAnimPriority[];
extern s32 data_021067c0;
extern s32 kSharedAnimBufferSizes[];
extern s32 sRacerAnimKeys[];
extern s32 data_021067f0[];
extern s32 data_021067f8[];
extern s32 data_02106800[];
extern s32 data_02106808[];
extern s32 data_02106810[];
extern s32 data_02106818[];
extern s32 data_02106820[];
extern s32 data_02106828[];
extern s32 data_02106830[];
extern s32 data_02106838[];
extern s32 data_02106840[];
extern s32 data_02106848[];
extern s32 data_02106850[];
extern s32 data_02106858[];
extern s32 data_02106860[];
extern s32 data_02106868[];
extern s32 data_02106870[];
extern s32 data_02106878[];
extern s32 data_02106880[];
extern s32 data_02106888[];
extern s32 data_02106890[];
extern s32 data_02106898[];
extern s32 data_021068a0[];
extern s32 data_021068a8[];
extern s32 data_021068b0[];
extern s32 data_021068b8[];
extern s32 data_021068c0[];
extern s32 data_021068c8[];
extern s32 data_021068d0[];
extern s32 data_021068d8[];
extern s32 data_021068e0[];
extern const char data_021068e8[];
extern char data_021068f8[];
extern char data_0210690c[];
extern const char data_02106920[];
extern char data_0210692c[];
extern char data_02106940[];
extern char data_02106950[];
extern char data_02106960[];
extern char data_02106974[];
extern char data_02106984[];
extern char data_0210699c[];
extern char data_021069ac[];
extern char data_021069bc[];
extern char data_021069cc[];
extern char data_021069d8[];
extern const char data_021069f4[];
extern const char data_02106a08[];
extern const char data_02106a1c[];
extern const char data_02106a30[];
extern const char data_02106a44[];
extern const char data_02106a54[];
extern const char data_02106a64[];
extern const char data_02106a74[];
extern const char data_02106a84[];
extern const char data_02106a94[];
extern const char data_02106aa4[];
extern const char data_02106ab4[];
extern const char data_02106ac4[];
extern const char data_02106ad4[];
extern const char data_02106ae4[];
extern const char data_02106af8[];
extern const char data_02106b10[];
extern const char data_02106b24[];
extern const char data_02106b34[];
extern const char data_02106b44[];
extern const char data_02106b5c[];
extern const char data_02106b74[];
extern const char data_02106b90[];
extern const char data_02106bac[];
extern const char data_02106bbc[];
extern const char data_02106bd0[];
extern const char data_02106be4[];
extern const char data_02106bf8[];
extern const char data_02106c08[];
extern const char data_02106c18[];
extern SharedAnimBuffers sSharedAnimBuffers;
extern u8 sSharedAnimBufferUsed[];

RacerAnimator *RacerAnimator_ctor(RacerAnimator *o, Racer *p);
RacerAnimator *RacerAnimator_dtor(RacerAnimator *o);
void RacerAnimator_Update(UnkO_0202e41c *o);
void RacerAnimator_PlaySpinLeft(RacerAnimator *o);
void RacerAnimator_PlaySpinRight(RacerAnimator *o);
void RacerAnimator_PlayFlipOut(RacerAnimator *o);
void RacerAnimator_PlayBoost(RacerAnimator *o);
void RacerAnimator_PlayPositiveReaction(RacerAnimator *o);
void RacerAnimator_PlayNegativeReaction(RacerAnimator *o);
void RacerAnimator_PlayTaunt(RacerAnimator *o);
void RacerAnimator_PlayGo(RacerAnimator *o);
void RacerAnimator_PlayJumpTakeOff(RacerAnimator *o);
void RacerAnimator_PlayJumpLand(RacerAnimator *o);
BOOL RacerAnimator_PlayTrick(RacerAnimator *o);
BOOL RacerAnimator_IsTrickDone(UnkStruct_0202f828 *o);
void RacerAnimator_Reset(s32 p0);
void RacerAnimator_StartAllStar(RacerAnimator *o);
void RacerAnimator_EndAllStar(RacerAnimator *p);
void RacerAnimator_PlayAllStarAction(RacerAnimator *o);
void RacerAnimator_PlayAllStarAction2(RacerAnimator *o);
void RacerAnimator_LoadSharedAnim(RacerAnimator *o, s32 idx);
void RacerAnimator_ReleaseSharedAnims(RacerAnimator *o);
void RacerAnimator_PlayAtFrame(UnkStruct_0202fc90 *o, s32 idx, s32 arg);
void __sinit_RacerAnimator_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACER_RACERANIMATOR_H */
