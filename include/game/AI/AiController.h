#ifndef GAME_AI_AICONTROLLER_H
#define GAME_AI_AICONTROLLER_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AiController AiController;
typedef struct Diff_02019818 Diff_02019818;
typedef struct Entity Entity;
typedef union MtxFx33 MtxFx33;
typedef struct PathNode PathNode;
typedef struct Prm_02019818 Prm_02019818;
typedef struct Racer Racer;
typedef struct UnkStruct_02019530_owner UnkStruct_02019530_owner;
typedef struct VecFx32 VecFx32;

struct AiController {
    /* 000 */ void *vtable;
    /* 004 */ Racer *racer;
    /* 008 */ VecFx32 prevPos;  /* 08..43: shared by the three controllers, used by RacerController_SendState */
    /* 014 */ VecFx32 prevVelocity;
    /* 020 */ MtxFx33 prevRotation;
    /* 044 */ s32 targetNode;  /* 1 none */
    /* 048 */ s32 recoverTimer;
    /* 04c */ u8 recoverForward;  /* 1 drive forward, 0 backward while recovering */
    /* 04d */ u8 pad_4d[0x3];
    /* 050 */ s32 stuckCount;
    /* 054 */ VecFx32 lastPos;
    /* 060 */ Entity *target;  /* boost pad or pickup */
    /* 064 */ s32 updateCounter;  /* starts at gridIndex, decides every 5 frames */
    /* 068 */ fx32 baseSpeedFactor;
    /* 06c */ fx32 speedFactor;
    /* 070 */ u32 flags;  /* AiFlags: 0x23, then 0xb2/0xb3/0xb3 by difficulty */
    /* 074 */ u8 boostStart;
    /* 075 */ u8 pad_75[0x3];
    /* 078 */ s32 pickupDelay;  /* in decisions of 5 frames */
    /* 07c */ s32 fireHoldCount;  /* decisions with fire held for a triple kind, released after 30 */
    /* 080 */ u32 linkMask;  /* branch choice per path link, new random value each lap */
    /* 084 */ u8 noPickupDelay;
    /* 085 */ u8 pad_85[0x3];
    /* 088 */ s32 difficulty;  /* 0..2 */
    /* 08c */ s32 role;  /* 0 slow, 1 normal, 2 fast; offline race only */
    /* 090 */ u8 firstUpdate;
    /* 091 */ u8 pad_91[0x3];
    /* 094 */ s32 fireBackTimer;
    /* 098 */ u8 driveWhenEliminated;
    /* 099 */ u8 pad_99[0x3];
    /* 09c */ s32 aheadDistance[3];  /* 5, 20, 120/210/240 */
    /* 0a8 */ s32 behindDistance[3];  /* 20, 40, 240/150/120 */
};

struct PathNode {
    /* 000 */ VecFx32 pos;
    /* 00c */ s16 up[3];  /* unit vector */
    /* 012 */ s16 side[3];  /* unit vector across the road */
    /* 018 */ s16 width;
    /* 01a */ u16 segment : 5;
    /* 01a */ u16 flags : 4;  /* PathNodeFlags */
    /* 01a */ u16 fogArea : 4;  /* seg10, f = none */
    /* 01a */ u16 zone : 3;  /* PathZone, seg10 */
    /* 01c */ fx32 distance;  /* along the segment */
};

struct Prm_02019818 {
    s32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c;
};

struct Diff_02019818 {
    s32 f0, f4;
    s32 f8[2];
    s32 f10, f14, f18;
    u32 f1c;
};

struct UnkStruct_02019530_owner { u8 pad0[0x69c]; u32 f69c; };

#ifdef __cplusplus
extern "C" {
#endif

extern Prm_02019818 kAiTuning;
extern u8 AiController_vtable[];
extern Diff_02019818 sAiDifficultyParams[];

AiController *AiController_ctor(AiController *p, UnkStruct_02019530_owner *owner);
void AiController_SetDifficulty(AiController *p, s32 lv);
void AiController_SetRole(AiController *p, s32 mode);
s32 AiController_AdvancePathNode(AiController *p, s32 id, s32 n);
void AiController_Update(AiController *p);
void AiController_FindTarget(AiController *o, s32 mode, s32 id);
void AiController_OnPickupReceived(u8 *p0);
void AiController_ResetPickupDelay(AiController *p);
BOOL AiController_ShouldUsePickup(AiController *p);
BOOL AiController_IsRacerInRange(AiController *p, s32 *dist, s32 *thr);
void AiController_Reset(AiController *p);
void AiController_dtor(void);
s32 AiController_deletingDtor(s32 p0);
void __sinit_AiController_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_AI_AICONTROLLER_H */
