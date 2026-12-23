#ifndef GAME_RACER_RACER_H
#define GAME_RACER_RACER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Camera/Camera.h"
#include "game/HUD/MinimapItem.h"
#include "game/Items/Pickup.h"
#include "game/Physics/Vehicle.h"
#include "game/Race/RacerCounters.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Bits38_0202c660 Bits38_0202c660;
typedef struct Bits_0202c660 Bits_0202c660;
typedef struct Cam_0202bed8 Cam_0202bed8;
typedef struct Camera Camera;
typedef struct CameraManager CameraManager;
typedef struct CameraView CameraView;
typedef struct CharacterInfo CharacterInfo;
typedef struct Ent18_0202999c Ent18_0202999c;
typedef struct Entity Entity;
typedef struct G84_01ff90ec G84_01ff90ec;
typedef struct Gear_01ffb00c Gear_01ffb00c;
typedef struct GhostNode GhostNode;
typedef struct GhostTrack GhostTrack;
typedef struct Kart_01ffb00c_Racer_UpdateDriving Kart_01ffb00c_Racer_UpdateDriving;
typedef struct Mdl_0202912c Mdl_0202912c;
typedef struct MinimapItem MinimapItem;
typedef struct Model Model;
typedef struct ModelAnim ModelAnim;
typedef struct Mtx33_01ffb00c Mtx33_01ffb00c;
typedef struct Mtx33_01ffced8 Mtx33_01ffced8;
typedef struct Mtx33_02027104 Mtx33_02027104;
typedef union MtxFx33 MtxFx33;
typedef struct Mtx_0202bed8 Mtx_0202bed8;
typedef struct Mtx_0202c660 Mtx_0202c660;
typedef struct Mtx_0202c9cc Mtx_0202c9cc;
typedef struct NameHash NameHash;
typedef struct Node_0202bed8 Node_0202bed8;
typedef struct Obj_01ffced8_Racer_UpdateFollowPath Obj_01ffced8_Racer_UpdateFollowPath;
typedef struct Obj_02027394_Racer_UpdateLighting Obj_02027394_Racer_UpdateLighting;
typedef struct Obj_02028d84 Obj_02028d84;
typedef struct Obj_0202912c Obj_0202912c;
typedef struct Obj_02029364_Racer_SetDriveState Obj_02029364_Racer_SetDriveState;
typedef struct Obj_0202ab14 Obj_0202ab14;
typedef struct Obj_0202d678_Racer_CreateHealthProps Obj_0202d678_Racer_CreateHealthProps;
typedef struct Obj_0202d830 Obj_0202d830;
typedef struct Obj_0202d9c8 Obj_0202d9c8;
typedef struct PartVt_0202d9c8 PartVt_0202d9c8;
typedef struct Part_0202d9c8 Part_0202d9c8;
typedef struct Prm_01ffd0b0 Prm_01ffd0b0;
typedef struct Projectile Projectile;
typedef struct Prop Prop;
typedef struct Racer Racer;
typedef struct RacerAnimator RacerAnimator;
typedef struct RacerController RacerController;
typedef struct RacerCounters RacerCounters;
typedef struct RacerFinishState RacerFinishState;
typedef struct RacerSharedData RacerSharedData;
typedef struct RacerSoundSource RacerSoundSource;
typedef struct RacerState RacerState;
typedef struct Racer_01ff90ec_Racer_Update Racer_01ff90ec_Racer_Update;
typedef struct Racer_0202688c_Racer_Respawn Racer_0202688c_Racer_Respawn;
typedef struct Racer_02026e48_Racer_CollideWithRacers Racer_02026e48_Racer_CollideWithRacers;
typedef struct Random Random;
typedef struct ResourceManager ResourceManager;
typedef struct RivalPair RivalPair;
typedef struct SafePoint SafePoint;
typedef struct Self_0202ca2c_RacerController_SendState Self_0202ca2c_RacerController_SendState;
typedef struct SharedAnimBuffers SharedAnimBuffers;
typedef struct Spark_0202ab14 Spark_0202ab14;
typedef struct State_0202c660 State_0202c660;
typedef struct Sub_0202ab14 Sub_0202ab14;
typedef struct Tab3_0202999c Tab3_0202999c;
typedef struct Track Track;
typedef struct TrackTable TrackTable;
typedef struct Trail Trail;
typedef struct Trail_0202ab14 Trail_0202ab14;
typedef struct Trap Trap;
typedef struct TripleShotHits TripleShotHits;
typedef struct Tune_0202d9c8 Tune_0202d9c8;
typedef struct Unk0202b8ac_Hash Unk0202b8ac_Hash;
typedef struct Unk0202b8ac_Kart_Racer_AnimateModelPart Unk0202b8ac_Kart_Racer_AnimateModelPart;
typedef struct Unk0202b8ac_V Unk0202b8ac_V;
typedef struct UnkObj_0202a7d4 UnkObj_0202a7d4;
typedef struct UnkObj_0202cfb0 UnkObj_0202cfb0;
typedef struct UnkRacer_02027f0c_Racer_OnRacerCollision UnkRacer_02027f0c_Racer_OnRacerCollision;
typedef struct UnkRacer_02028634_Racer_SpinOutFromNormal UnkRacer_02028634_Racer_SpinOutFromNormal;
typedef struct UnkRes_0202cfb0 UnkRes_0202cfb0;
typedef struct UnkStruct_020261e0_Racer_dtor UnkStruct_020261e0_Racer_dtor;
typedef struct UnkStruct_020264ac_Racer_deletingDtor UnkStruct_020264ac_Racer_deletingDtor;
typedef struct UnkStruct_02027104 UnkStruct_02027104;
typedef struct UnkStruct_02027104_sub UnkStruct_02027104_sub;
typedef struct UnkStruct_02027664 UnkStruct_02027664;
typedef struct UnkStruct_02028a4c UnkStruct_02028a4c;
typedef struct UnkStruct_020290b0_Racer_SetAllStarModel UnkStruct_020290b0_Racer_SetAllStarModel;
typedef struct UnkStruct_02029784_Racer_ShowPickupEffect UnkStruct_02029784_Racer_ShowPickupEffect;
typedef struct UnkStruct_0202c5c4_Racer_OnDisconnected UnkStruct_0202c5c4_Racer_OnDisconnected;
typedef struct UnkStruct_0202ce48 UnkStruct_0202ce48;
typedef struct UnkStruct_0202cf00 UnkStruct_0202cf00;
typedef struct UnkStruct_0202d7a4_Racer_SetHealth UnkStruct_0202d7a4_Racer_SetHealth;
typedef struct VecFx32 VecFx32;
typedef struct Vec_01ffb00c Vec_01ffb00c;
typedef struct Vec_01ffced8 Vec_01ffced8;
typedef struct Vec_02026e48 Vec_02026e48;
typedef struct Vec_02027f0c Vec_02027f0c;
typedef struct Vec_02028634 Vec_02028634;
typedef struct Vec_02028d84 Vec_02028d84;
typedef struct Vec_0202cf00 Vec_0202cf00;
typedef struct Vec_0202cfb0 Vec_0202cfb0;
typedef struct Vehicle Vehicle;

typedef enum JumpState {
    JUMP_NONE = 0,
    JUMP_ARMED = 1,
    JUMP_HOMING = 2
} JumpState;

typedef enum CueState {
    CUE_OFF = 0,
    CUE_START = 1,
    CUE_PLAYING = 2,
    CUE_STOP = 3
} CueState;

typedef enum SoundSourceState {
    SOURCE_TRACKING = 0,
    SOURCE_FADE_IN = 1,
    SOURCE_FADE_OUT = 2
} SoundSourceState;

typedef enum VoiceGroup {
    VOICE_POSITIVE = 0,
    VOICE_NEGATIVE = 1,
    VOICE_WIN = 2,
    VOICE_LOSE = 3,
    VOICE_ATTACK = 4,
    VOICE_INTRO = 5,
    VOICE_ALL_STAR = 6,
    VOICE_GROUP_COUNT = 7
} VoiceGroup;

typedef enum AllStarMove {
    ALL_STAR_TOUCH = 20,
    ALL_STAR_DANCE = 21,
    ALL_STAR_SONIC_SHADOW = 22,
    ALL_STAR_AMY = 23,
    ALL_STAR_VIRTUA_FIGHTER = 24,
    ALL_STAR_EGGMAN = 25,
    ALL_STAR_ALEX_KIDD = 26,
    ALL_STAR_OPA_OPA = 27,
    ALL_STAR_HOUSE_OF_THE_DEAD = 28,
    ALL_STAR_KNUCKLES = 29,
    ALL_STAR_RYO = 30,
    ALL_STAR_BONANZA_BROS = 31,
    ALL_STAR_BEAT = 32
} AllStarMove;

typedef enum AllStarAnimState {
    ALL_STAR_ANIM_NONE = 0,
    ALL_STAR_ANIM_ON_1 = 1,
    ALL_STAR_ANIM_ON_2 = 2,
    ALL_STAR_ANIM_ACTIVE = 3,
    ALL_STAR_ANIM_OFF_1 = 4,
    ALL_STAR_ANIM_OFF_2 = 5
} AllStarAnimState;

struct CameraManager {
    /* 000 */ Camera *cameras[7];  /* by CameraId */
    /* 01c */ Camera *current;
    /* 020 */ s32 currentId;  /* CameraId */
    /* 024 */ Entity *target;  /* normally the local Racer; others compare it with their racer */
    /* 028 */ CameraView view;  /* start: eye 0, at (1,0,0), up (0,1,0), fov 10 */
    /* 050 */ CameraView blendFrom;  /* view at the last camera switch, at moved to eye + direction * 100 */
    /* 078 */ s32 blendFrames;  /* length of the blend; 0 = cut */
    /* 07c */ s32 blendFramesLeft;
    /* 080 */ u8 isFadingIn;  /* 1 until the first white fade has ended */
    /* 081 */ u8 pad_81[0x3];
    /* 084 */ fx32 blendWeight;  /* weight of blendFrom, from 1.0 to 0, moved by a spring */
    /* 088 */ fx32 blendVelocity;
};

struct CharacterInfo {
    /* 000 */ const char *folder;  /* "Sonic", "Big_The_Cat", ... used in Characters/%s/Player.pkg */
    /* 004 */ fx32 bodyRadius;  /* 0 in the ROM; filled from the model bounds by Racer_Init */
    /* 008 */ fx32 bodyLengthRatio;  /* 0 in the ROM; filled by Racer_Init */
    /* 00c */ s32 vehicleType;  /* VehicleType */
    /* 010 */ const char *shortName;
    /* 014 */ const char *code;  /* 3 letters, used in voice file names */
};

struct GhostNode {
    /* 000 */ s16 x;  /* whole units */
    /* 002 */ s16 y;
    /* 004 */ s16 z;
    /* 006 */ s8 dirX;  /* velocity direction >> 6 */
    /* 007 */ s8 dirZ;
};

struct GhostTrack {
    /* 000 */ GhostNode *nodes;
    /* 004 */ s32 count;
};

struct RacerState {
    /* 000 */ VecFx32 pos;
    /* 00c */ VecFx32 velocity;
    /* 018 */ VecFx32 acceleration;
    /* 024 */ s32 quaternion[4];
    /* 034 */ u32 drifting : 1;  /* 0x3f none */
    /* 034 */ u32 onGround : 1;
    /* 034 */ u32 accelerate : 1;
    /* 034 */ u32 brake : 1;
    /* 034 */ u32 reversing : 1;
    /* 034 */ u32 fireBackwards : 1;
    /* 034 */ u32 boosting : 1;
    /* 034 */ u32 initialBoost : 1;
    /* 034 */ u32 pickupKind : 5;
    /* 034 */ u32 holdTime : 6;
    /* 034 */ u32 pickupCount : 2;
    /* 034 */ u32 target0 : 2;
    /* 034 */ u32 target1 : 2;
    /* 034 */ u32 target2 : 2;
    /* 034 */ u32 shotAge : 5;
    /* 038 */ u32 driftCharge : 9;
};

struct RacerSoundSource {
    /* 000 */ s32 level;  /* 0 silent .. 5000 full */
    /* 004 */ s32 type;  /* vehicle type or trap type of the source */
    /* 008 */ fx32 distance;
    /* 00c */ Entity *source;
    /* 010 */ s32 state;  /* SoundSourceState */
};

struct SafePoint {
    /* 000 */ s32 node;
    /* 004 */ s32 lap;
    /* 008 */ VecFx32 pos;
};

struct TripleShotHits {
    /* 000 */ Racer *victims[2];
};

struct Racer {
    /* 000 */ Vehicle base;
    /* 658 */ u8 flashRequest;  /* set by a respawn */
    /* 659 */ u8 pad_659[0x3];
    /* 65c */ s32 timeSinceRespawn;
    /* 660 */ u8 resetSafePoints;
    /* 661 */ u8 playLandingAnim;
    /* 662 */ u8 pad_662[0x2];
    /* 664 */ s32 airFrames;
    /* 668 */ RacerSoundSource opponentSound;
    /* 67c */ RacerSoundSource trapSound;
    /* 690 */ s32 nearestTrapType;
    /* 694 */ fx32 nearestTrapDistance;
    /* 698 */ Trap *nearestTrap;
    /* 69c */ s32 gridIndex;
    /* 6a0 */ RacerController *controller;
    /* 6a4 */ RacerController *finishController;  /* AI, drives after the finish */
    /* 6a8 */ fx32 maxSpeed;  /* x14 x5 */
    /* 6ac */ fx32 enginePower;
    /* 6b0 */ fx32 initialBoostSpeed;
    /* 6b4 */ fx32 initialBoostEnginePower;
    /* 6b8 */ fx32 boostSpeed;  /* x5 */
    /* 6bc */ fx32 boostEnginePower;
    /* 6c0 */ fx32 maxReverseSpeed;
    /* 6c4 */ fx32 reverseEnginePower;
    /* 6c8 */ fx32 engineFriction;
    /* 6cc */ fx32 brakeStrength;
    /* 6d0 */ fx32 turnSpeed;
    /* 6d4 */ fx32 turnLimit;
    /* 6d8 */ fx32 unk_6d8;  /* turnSpeed and turnLimit times a constant; written, no reader found */
    /* 6dc */ fx32 unk_6dc;
    /* 6e0 */ fx32 turnDampening;
    /* 6e4 */ fx32 driftTurnSpeed;
    /* 6e8 */ fx32 driftTurnLimit;
    /* 6ec */ fx32 driftTurnDamp;
    /* 6f0 */ fx32 driftAssist;
    /* 6f4 */ fx32 driftControl;
    /* 6f8 */ fx32 driftMinAngle;
    /* 6fc */ fx32 driftMaxAngle;
    /* 700 */ fx32 driftTrackDirectionInfluence;  /* always 2.0 */
    /* 704 */ fx32 friction;
    /* 708 */ fx32 driftFriction;
    /* 70c */ fx32 driftSpeedIncrease;
    /* 710 */ fx32 airControl;
    /* 714 */ fx32 homingAirControl;
    /* 718 */ fx32 gravity;
    /* 71c */ fx32 collisionMultiplier;
    /* 720 */ s32 boostTime[3];  /* drift frames for a boost of 0.15, 0.5 and 1.0 */
    /* 72c */ s32 maxBoost;
    /* 730 */ s32 unk_730;
    /* 734 */ s32 unk_734;
    /* 738 */ s32 unk_738;
    /* 73c */ s32 unk_73c;
    /* 740 */ s32 unk_740;
    /* 744 */ s32 unk_744;
    /* 748 */ s32 gearCount;  /* 3, flyers 1 */
    /* 74c */ NameHash wheelFrontRight;  /* model part names */
    /* 750 */ NameHash wheelFrontLeft;
    /* 754 */ NameHash wheelBack;
    /* 758 */ NameHash propeller;
    /* 75c */ NameHash body;
    /* 760 */ NameHash unk_760;
    /* 764 */ RacerAnimator *animator;
    /* 768 */ Trail *trail;  /* Sonic, Shadow and Knuckles only */
    /* 76c */ Prop *allStarFxProp;  /* "BASE_ASFX" */
    /* 770 */ Prop *shieldProp;
    /* 774 */ Prop *boostFlames[2];  /* the second only when flameOffset.x > 0 */
    /* 77c */ VecFx32 flameScale;
    /* 788 */ VecFx32 flameOffset;  /* from sBoostFlameOffsets */
    /* 794 */ u16 flameColours[2];
    /* 798 */ s32 visibleFrames;  /* model was drawn; 0 hides the attached props */
    /* 79c */ Prop *pickupFxProp;
    /* 7a0 */ Prop *danceProp;  /* shown while danceTimer runs */
    /* 7a4 */ u16 danceColour;
    /* 7a6 */ u8 pad_7a6[0x2];
    /* 7a8 */ Prop *healthProps[3];  /* props health03, health02, health01, visible for health 1, 2, 3 */
    /* 7b4 */ RacerCounters counters;  /* seg07 */
    /* 7e8 */ MinimapItem minimapItem;
    /* 7fc */ s32 pathAssistTimer;
    /* 800 */ fx32 pathAssistSteer;
    /* 804 */ VecFx32 groundLight;
    /* 810 */ u8 isTargetable;
    /* 811 */ u8 pad_811[0x3];
    /* 814 */ s32 state;  /* RacerState */
    /* 818 */ s32 boostSoundState;  /* CueState */
    /* 81c */ s32 engineSoundState;
    /* 820 */ s32 gearShiftVolume;
    /* 824 */ s32 delayedCueTimer;
    /* 828 */ s32 delayedCueRepeat;
    /* 82c */ u32 delayedCue;
    /* 830 */ s32 volumeAttenuation;  /* by distance to the camera */
    /* 834 */ s32 controllerType;  /* ControllerType, seg06 */
    /* 838 */ s32 vehicleType;
    /* 83c */ s32 character;
    /* 840 */ fx32 steerInput;
    /* 844 */ u8 accelerate;
    /* 845 */ u8 brake;
    /* 846 */ u8 driftButton;
    /* 847 */ u8 pad_847[0x1];
    /* 848 */ u8 trickButton;
    /* 849 */ u8 pad_849[0x3];
    /* 84c */ s32 trickCount;
    /* 850 */ s32 unk_850;  /* set to 0 only */
    /* 854 */ fx32 boostStrength;
    /* 858 */ u8 pitchBackInput;  /* also: fire backwards */
    /* 859 */ u8 pitchForwardInput;
    /* 85a */ u8 isDrifting;
    /* 85b */ u8 pad_85b[0x1];
    /* 85c */ s32 driftTime;
    /* 860 */ s32 driftTimeout;
    /* 864 */ u8 driftAgainstTrack;
    /* 865 */ u8 driftSide;
    /* 866 */ u8 lookBehind;
    /* 867 */ u8 pad_867[0x1];
    /* 868 */ s32 unk_868;
    /* 86c */ fx32 gripRecovery;
    /* 870 */ u8 fireHeld;
    /* 871 */ u8 pad_871[0x3];
    /* 874 */ s32 fireDelay;
    /* 878 */ s32 pickupCount;
    /* 87c */ u8 isPickupUnlimited;
    /* 87d */ u8 prevFire;
    /* 87e */ u8 prevTrickInput;
    /* 87f */ u8 pad_87f[0x1];
    /* 880 */ s32 fireHeldFrames;
    /* 884 */ s32 netShotAge;
    /* 888 */ VecFx32 netShotPos;
    /* 894 */ u8 netTargets[3];
    /* 897 */ u8 pad_897[0x1];
    /* 898 */ s32 defencesHit;  /* challenge 44, tentative */
    /* 89c */ s32 immunityTimer;  /* +8a0 counts up, 0 at a hit; read by AiController_ShouldUsePickup */
    /* 8a0 */ s32 framesSinceHit;
    /* 8a4 */ s32 bumperHits;  /* challenge 43 */
    /* 8a8 */ u8 rocketStartReady;
    /* 8a9 */ u8 pad_8a9[0x3];
    /* 8ac */ s32 allStarBoostTimer;
    /* 8b0 */ VecFx32 postDriftDir;
    /* 8bc */ fx32 postDriftBlend;
    /* 8c0 */ u8 isSliding;  /* set with isDrifting at the start of a drift, cleared by hits; for net racers the drift bit; difference to isDrifting not clear */
    /* 8c1 */ u8 pad_8c1[0x3];
    /* 8c4 */ fx32 speed;
    /* 8c8 */ fx32 turnRate;
    /* 8cc */ fx32 driftTurnRate;
    /* 8d0 */ fx32 unk_8d0;
    /* 8d4 */ VecFx32 pathDirection;
    /* 8e0 */ s32 previousNode;
    /* 8e4 */ fx32 bodyPitch;  /* +8ec turns about the forward axis (proven); pitch is not proven */
    /* 8e8 */ fx32 bodyPitchKick;
    /* 8ec */ fx32 bodyRoll;
    /* 8f0 */ fx32 bodyRollKick;
    /* 8f4 */ u8 pad_8f4[0x8];
    /* 8fc */ s32 health;  /* 0..3, battle modes */
    /* 900 */ fx32 wheelAngle;
    /* 904 */ u8 isScraping;
    /* 905 */ u8 pad_905[0x3];
    /* 908 */ s32 spinOutTimer;  /* 30 */
    /* 90c */ s32 wallAssistTimer;
    /* 910 */ VecFx32 pendingImpulse;  /* push of a racer collision */
    /* 91c */ s32 boostMeter;  /* 0..maxBoost */
    /* 920 */ s32 initialBoostTimer;  /* +924: set by Racer_SetDriveState, 40 at a boost start, 300 for state 4; does not end the state; while it runs a collision counts as made with a boost */
    /* 924 */ s32 stateTimer;
    /* 928 */ s32 allStarEnergy;  /* 0..10000 */
    /* 92c */ u8 isBoostExtended;  /* tentative */
    /* 92d */ u8 pad_92d[0x3];
    /* 930 */ s32 allStarEnergyCooldown;
    /* 934 */ s32 prevRacePosition;
    /* 938 */ s32 heldPickup;  /* PickupKind, AllStarMove */
    /* 93c */ s32 lastFiredKind;
    /* 940 */ s32 lastFiredHoldTime;
    /* 944 */ s32 lastFiredCount;
    /* 948 */ u8 lastFiredBackwards;  /* sent to other consoles */
    /* 949 */ u8 pad_949[0x3];
    /* 94c */ s32 shieldTimer;  /* 420 */
    /* 950 */ s32 unk_950;
    /* 954 */ s32 flippedViewTimer;  /* 300 */
    /* 958 */ s32 allStarTimer;  /* 600; Amy, Alex Kidd and Opa-Opa 900 */
    /* 95c */ s32 danceTimer;  /* 600 */
    /* 960 */ s32 squashTimer;  /* 300 */
    /* 964 */ s32 smokeTimer;
    /* 968 */ s32 unk_968;
    /* 96c */ s32 unk_96c;
    /* 970 */ u8 unk_970;
    /* 971 */ u8 pad_971[0x1];
    /* 972 */ u16 unk_972;
    /* 974 */ u8 hasUsedAllStar;
    /* 975 */ u8 isHidden;
    /* 976 */ u8 pad_976[0x2];
    /* 978 */ s32 followPathTimer;
    /* 97c */ u8 isRespawning;
    /* 97d */ u8 pad_97d[0x3];
    /* 980 */ s32 respawnTimer;  /* 30 */
    /* 984 */ u8 respawnRequested;
    /* 985 */ u8 respawnForced;
    /* 986 */ u8 pad_986[0x2];
    /* 988 */ s32 flipOutTimer;
    /* 98c */ MtxFx33 flipOutRotation;
    /* 9b0 */ s32 gear;
    /* 9b4 */ fx32 engineRevs;
    /* 9b8 */ s32 boostedLineCrossings;  /* challenge 30 */
    /* 9bc */ u8 hasCollided;
    /* 9bd */ u8 hasFallen;
    /* 9be */ u8 wasLastAfterLap1;
    /* 9bf */ u8 ledLastTwoLaps;
    /* 9c0 */ Racer *lastRammer;
    /* 9c4 */ s32 lastRamTime;
    /* 9c8 */ s32 rivalHits;
    /* 9cc */ s32 allStarHits;  /* racers hit in one all-star move; challenge 32 at 3; reset when a move starts */
    /* 9d0 */ s32 unk_9d0;  /* set to 0 only */
    /* 9d4 */ s32 unk_9d4;
    /* 9d8 */ s32 lappedRacerFrames;  /* tentative */
    /* 9dc */ MtxFx33 visualRot;
    /* a00 */ VecFx32 leanPos;
    /* a0c */ MtxFx33 leanRot;
    /* a30 */ MtxFx33 slideRot;
    /* a54 */ fx32 leanAngle;
    /* a58 */ fx32 wheelieAngle;
    /* a5c */ s32 wheelieTime;
    /* a60 */ VecFx32 velocity;
    /* a6c */ VecFx32 acceleration;
    /* a78 */ u8 isReversing;
    /* a79 */ u8 pad_a79[0x3];
    /* a7c */ fx32 hoverHeight;
    /* a80 */ Random random;  /* size 18 */
    /* a98 */ s32 lapTime;
    /* a9c */ s32 lapStart;
    /* aa0 */ s32 bestLap;
    /* aa4 */ s32 timeToBeat;
    /* aa8 */ s32 raceTime;
    /* aac */ s32 netTimeOffset;
    /* ab0 */ s32 unk_ab0[2];  /* only ever set to 0 */
    /* ab8 */ s32 unk_ab8[2];  /* copy of unk_ab0 at the best lap; sent in RacerFinishState */
    /* ac0 */ s32 completedLaps;  /* 1 or -1 */
    /* ac4 */ s32 lapDirection;
    /* ac8 */ s32 wrongWayFrames;
    /* acc */ u8 isFinished;
    /* acd */ u8 hasPassed;
    /* ace */ u8 isEliminated;
    /* acf */ u8 crossedLineOffTrack;
    /* ad0 */ s32 jumpState;
    /* ad4 */ VecFx32 jumpTarget;
    /* ae0 */ fx32 jumpDistance;
    /* ae4 */ SafePoint safePoints[5];
    /* b48 */ s32 safePointIndex;
    /* b4c */ fx32 yawRate;
    /* b50 */ s32 pathNode;
    /* b54 */ fx32 pathFraction;
    /* b58 */ s32 racePosition;
    /* b5c */ fx32 lateralOffset;
    /* b60 */ u8 unk_b60;
    /* b61 */ u8 useSurfaceGravity;
    /* b62 */ u8 useWorldGravity;
    /* b63 */ u8 pad_b63[0x1];
    /* b64 */ u32 engineMaxCue;  /* StringKey of "<name>_Max", ... */
    /* b68 */ u32 engineMinCue;
    /* b6c */ u32 skidCue;
    /* b70 */ u8 surfaceSoundOn;
    /* b71 */ u8 pad_b71[0x3];
    /* b74 */ s32 surfaceSound;
    /* b78 */ s32 engineCueState;
    /* b7c */ u8 engineStartRequest;
    /* b7d */ u8 engineStopRequest;
    /* b7e */ u8 driftCuePlaying;
    /* b7f */ u8 pad_b7f[0x1];
    /* b80 */ fx32 pitchBase;
    /* b84 */ fx32 pitchRange;
    /* b88 */ fx32 pitch;
    /* b8c */ fx32 unk_b8c;
    /* b90 */ s32 positionVoiceCooldown;  /* 300 360 */
    /* b94 */ s32 attackVoiceCooldown;
    /* b98 */ u8 voiceCounts[VOICE_GROUP_COUNT];
    /* b9f */ u8 pad_b9f[0x1];
    /* ba0 */ s32 netPlayer;
    /* ba4 */ u8 isResultSent;  /* by Race_SendRacerResult */
    /* ba5 */ u8 isDisconnected;
    /* ba6 */ u8 pad_ba6[0x2];
    /* ba8 */ VecFx32 netVelocity;
    /* bb4 */ MtxFx33 netTurn;
    /* bd8 */ s32 netRespawnFlagTimer;
    /* bdc */ Model *ghostModels[2];
    /* be4 */ GhostTrack recordTrack;
    /* bec */ GhostTrack playTrack;
    /* bf4 */ VecFx32 ghostPos;
    /* c00 */ MtxFx33 ghostRot;
    /* c24 */ u8 isRecordingGhost;
    /* c25 */ u8 isPlayingGhost;
    /* c26 */ u8 pad_c26[0x2];
    /* c28 */ MinimapItem *ghostMinimapItems[2];
    /* c30 */ ModelAnim *ghostAnims[2];
    /* c38 */ s32 ghostCharacter;
    /* c3c */ u8 areGhostModelsSwapped;
    /* c3d */ u8 pad_c3d[0x3];
    /* c40 */ VecFx32 smoothedUp;
    /* c4c */ Model *allStarModel;
    /* c50 */ u8 isAllStarModelShown;
    /* c51 */ u8 hasAllStarModel;
    /* c52 */ u8 ownsAllStarTexture;
    /* c53 */ u8 pad_c53[0x1];
    /* c54 */ fx32 lodBias;
    /* c58 */ u8 tripleShotSlot;
    /* c59 */ u8 pad_c59[0x3];
    /* c5c */ TripleShotHits tripleShotHits[2];
    /* c6c */ u8 canDrift;  /* set per mode and mission */
    /* c6d */ u8 canUsePickups;
    /* c6e */ u8 canBoost[3];
    /* c71 */ u8 canDoTricks;
    /* c72 */ u8 canLookBehind;
};

struct RacerFinishState {
    /* 000 */ s32 raceTime;  /* Racer+aa8, +aa0, +ab8, +abc */
    /* 004 */ s32 bestLap;
    /* 008 */ s32 unk_08;
    /* 00c */ s32 unk_0c;
    /* 010 */ s32 completedLaps;
    /* 014 */ s32 eliminated;
    /* 018 */ s32 passed;
    /* 01c */ s32 counters[12];
};

struct RacerSharedData {
    /* 000 */ s32 isAllStarModelLoaded;
    /* 004 */ void *paletteBuffer;  /* 800 bytes */
    /* 008 */ void *textureBuffer;  /* 6c00 bytes of texture memory */
    /* 00c */ s32 debugForcedPickup;  /* own symbol gDebugForcedPickup, gDebugForcedPickup of seg06 */
    /* 010 */ s32 unk_10;  /* switch: boost meter fills by 7 per frame without a boost */
    /* 014 */ s32 unk_14;  /* switch: drift, air time and boosts add to the boost meter */
    /* 018 */ s32 unk_18;  /* switch: a boost ends the drift; no writer found for the three */
};

struct RivalPair {
    /* 000 */ s32 character;
    /* 004 */ s32 rival;
};

struct SharedAnimBuffers {
    /* 000 */ u8 isInUse;
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ void **buffers;
};

struct UnkObj_0202a7d4 {
    u8 pad0[0x72c];
    s32 f72c;
    u8 pad730[0x768 - 0x730];
    Trail *f768;
    u8 pad76c[0x774 - 0x76c];
    s32 f774;
    u8 pad778[0x7a4 - 0x778];
    u16 h7a4;
    u8 pad7a6[0x7b4 - 0x7a6];
    u8 sub[0x30];
    s32 f7e4;
    u8 pad7e8[0x814 - 0x7e8];
    s32 f814;
    u8 pad818[0x824 - 0x818];
    s32 f824;
    s32 f828;
    u32 f82c;
    u8 pad830[4];
    s32 f834;
    u8 pad838[4];
    s32 f83c;
    u8 pad840[0x854 - 0x840];
    s32 f854;
    u8 pad858[0x91c - 0x858];
    s32 f91c;
    u8 pad920[0x938 - 0x920];
    s32 f938;
    u8 pad93c[0x958 - 0x93c];
    s32 f958;
    s32 f95c;
};

struct Unk0202b8ac_Hash {
    u32 v;
};

struct Mtx_0202c660 { s32 m[9]; };

struct Bits_0202c660 {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 f8 : 5;
    u32 f13 : 6;
    u32 f19 : 2;
    u32 f21 : 2;
    u32 f23 : 2;
    u32 f25 : 2;
    u32 f27 : 5;
};

struct Bits38_0202c660 {
    u32 f0 : 9;
    u32 rest : 23;
};

struct State_0202c660 {
    VecFx32 pos;
    VecFx32 vel;
    VecFx32 rot;
    s32 q[4];
    Bits_0202c660 fl;
    Bits38_0202c660 f38;
};

struct Trail_0202ab14 {
    GhostNode *pts;
    s32 n;
};

struct Spark_0202ab14 {
    u8 pad0[4];
    u8 on;
};

struct Sub_0202ab14 {
    u8 pad0[0x18];
    VecFx32 vel;
};

struct Obj_0202ab14 {
    u8 pad0[4];
    VecFx32 pos;           /* 0x004 */
    Sub_0202ab14 sub;           /* 0x010 */
    u8 pad34[0x814 - 0x34];
    s32 f814;                   /* 0x814 */
    u8 pad818[0x834 - 0x818];
    s32 f834;                   /* 0x834 */
    u8 pad838[4];
    s32 f83c;                   /* 0x83c */
    u8 pad840[0x898 - 0x840];
    s32 f898;                   /* 0x898 */
    u8 pad89c[0x9b8 - 0x89c];
    s32 f9b8;                   /* 0x9b8 */
    u8 pad9bc[0xa98 - 0x9bc];
    u32 fa98;                   /* 0xa98 */
    u32 fa9c;                   /* 0xa9c */
    u32 faa0;                   /* 0xaa0 */
    u32 faa4;                   /* 0xaa4 */
    u8 padaa8[0xab0 - 0xaa8];
    s32 fab0;                   /* 0xab0 */
    s32 fab4;                   /* 0xab4 */
    s32 fab8;                   /* 0xab8 */
    s32 fabc;                   /* 0xabc */
    s32 fac0;                   /* 0xac0 */
    u8 padac4[0xbdc - 0xac4];
    Spark_0202ab14 *fbdc;       /* 0xbdc */
    Spark_0202ab14 *fbe0;       /* 0xbe0 */
    Trail_0202ab14 trail[2];    /* 0xbe4 */
    u8 padbf4[0xc24 - 0xbf4];
    u8 bc24;                    /* 0xc24 */
    u8 bc25;                    /* 0xc25 */
    u8 padc26[0xc3c - 0xc26];
    u8 bc3c;                    /* 0xc3c */
};

struct UnkStruct_02028a4c {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    s32 fc;
    u8 pad10[0x764 - 0x10];
    s32 f764;
    u8 pad768[0x7b4 - 0x768];
    u8 f7b4[0x85a - 0x7b4];
    u8 f85a;
    u8 pad85b[0x8c0 - 0x85b];
    u8 f8c0;
    u8 pad8c1[0x928 - 0x8c1];
    s32 f928;
    u8 pad92c[0x930 - 0x92c];
    s32 f930;
    u8 pad934[0xa60 - 0x934];
    fx32 fa60[3];
};

struct Mdl_0202912c {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x14 - 0xf];
    void **f14;
    u8 pad18[0x20 - 0x18];
    void *f20;
    void *f24;
    void *f28;
    u8 pad2c;
    u8 f2d;
    u8 pad2e[0x7c - 0x2e];
    void *f7c;
    void *f80;
};

struct Obj_0202912c {
    u8 pad0[4];
    u8 f4[0xc];
    u8 f10[0x24];
    u8 f34[0x83c - 0x34];
    s32 f83c;
    u8 pad840[0xc4c - 0x840];
    Mdl_0202912c *fc4c;
    u8 padc50[2];
    u8 fc52;
};

struct UnkStruct_02027664 {
    u8 pad0[0x6a0];
    s32 f6a0;
    s32 f6a4;
    s32 f6a8;
    s32 f6ac;
    s32 f6b0;
    s32 f6b4;
    s32 f6b8;
    s32 f6bc;
    s32 f6c0;
    s32 f6c4;
    s32 f6c8;
    s32 f6cc;
    s32 f6d0;
    s32 f6d4;
    s32 f6d8;
    s32 f6dc;
    s32 f6e0;
    s32 f6e4;
    s32 f6e8;
    s32 f6ec;
    s32 f6f0;
    s32 f6f4;
    s32 f6f8;
    s32 f6fc;
    s32 f700;
    s32 f704;
    s32 f708;
    s32 f70c;
    s32 f710;
    s32 f714;
    s32 f718;
    s32 f71c;
    s32 f720;
    s32 f724;
    s32 f728;
    s32 f72c;
    s32 f730;
    s32 f734;
    s32 f738;
    s32 f73c;
    s32 f740;
    s32 f744;
    s32 f748;
    u8 pad74c[0x834 - 0x74c];
    s32 f834;
    s32 f838;
    s32 f83c;
};

struct Vec_02028d84 { fx32 x, y, z; };

struct Obj_02028d84 {
    u32 f0;
    Vec_02028d84 pos;
    u8 pad10[0x83c - 0x10];
    s32 f83c;
    u8 pad840[0xb94 - 0x840];
    u32 fb94;
    u8 padb98[1];
    u8 fb99;
    u8 padb9a[2];
    u8 fb9c;
};

struct UnkStruct_0202ce48 {
    u8 pad0[0x69c];
    s32 f69c;
    u8 pad6a0[0x7b4 - 0x6a0];
    u8 t7b4[0x834 - 0x7b4];
    s32 f834;
    u8 pad838[0xaa0 - 0x838];
    s32 faa0;
    u8 padaa4[4];
    s32 faa8;
    u8 padaac[0xab8 - 0xaac];
    s32 fab8;
    s32 fabc;
    s32 fac0;
    u8 padac4[0xacd - 0xac4];
    u8 facd;
    u8 face;
};

struct Mtx_0202c9cc { s32 m[9]; };

struct G84_01ff90ec { u8 pad0[0x10]; s32 f10; s32 f14; };

struct PartVt_0202d9c8 {
    u8 pad0[0x38];
    void (*set)(Part_0202d9c8 *p, s32 v);
};

struct Part_0202d9c8 {
    PartVt_0202d9c8 *vt;
};

struct Obj_0202d9c8 {
    u8 pad0[0x720];
    s32 thr[3];                 /* 0x720 */
    u8 pad72c[0x770 - 0x72c];
    Part_0202d9c8 *part0;       /* 0x770 */
    Part_0202d9c8 *parts[2];    /* 0x774 */
    s32 lv[3];                  /* 0x77c */
    u8 pad788[0x794 - 0x788];
    u16 col[2];                 /* 0x794 */
    s32 hold;                   /* 0x798 */
    u8 pad79c[4];
    Part_0202d9c8 *part1;       /* 0x7a0 */
    u8 pad7a4[0x814 - 0x7a4];
    s32 mode;                   /* 0x814 */
    u8 pad818[0x83c - 0x818];
    s32 state;                  /* 0x83c */
    u8 pad840[0x84c - 0x840];
    s32 timer;                  /* 0x84c */
    u8 pad850[0x85c - 0x850];
    s32 val;                    /* 0x85c */
};

struct Tune_0202d9c8 {
    u8 pad0[0x3c];
    s32 f3c;
};

struct Mtx33_02027104 { fx32 m[9]; };

struct UnkStruct_02027104_sub {
    u8 pad0[0x114];
    s32 f114;
};

struct UnkStruct_02027104 {
    u8 pad0[0x10];
    Mtx33_02027104 f10;
    u8 pad34[0xf0 - 0x34];
    u8 ff0[0xc];
    u8 padfc[0x120 - 0xfc];
    u8 f120;
    u8 pad121[0x764 - 0x121];
    UnkStruct_02027104_sub *f764;
    u8 pad768[0x838 - 0x768];
    s32 f838;
    u8 pad83c[0x85a - 0x83c];
    u8 f85a;
    u8 pad85b[0x8c8 - 0x85b];
    s32 f8c8;
    s32 f8cc;
    u8 pad8d0[0x8e4 - 0x8d0];
    s32 f8e4;
    u8 pad8e8[0x8ec - 0x8e8];
    s32 f8ec;
};

struct Mtx33_01ffb00c { fx32 m[9]; };

struct Gear_01ffb00c { fx32 v[6]; };

struct Mtx33_01ffced8 { fx32 m[9]; };

struct Mtx_0202bed8 {
    VecFx32 r[3];
};

struct Node_0202bed8 {
    s16 pos[3];
    s8 dx, dz;
};

struct Cam_0202bed8 {
    u8 pad0[4];
    VecFx32 pos;          /* 0x004 */
    Mtx_0202bed8 mtx;          /* 0x010 */
    u8 pad34[0xa98 - 0x34];
    s32 fa98;                  /* 0xa98 */
    u8 pada9c[0xacc - 0xa9c];
    u8 facc;                   /* 0xacc */
    u8 padacd[0xbdc - 0xacd];
    Model *fbdc[2];    /* 0xbdc */
    Node_0202bed8 *fbe4;       /* 0xbe4 */
    s32 fbe8;                  /* 0xbe8 */
    Node_0202bed8 *fbec;       /* 0xbec */
    s32 fbf0;                  /* 0xbf0 */
    VecFx32 fbf4;         /* 0xbf4 */
    Mtx_0202bed8 fc00;         /* 0xc00 */
    u8 fc24;                   /* 0xc24 */
    u8 fc25;                   /* 0xc25 */
    u8 padc26[2];
    u8 *fc28[2];               /* 0xc28 */
    u8 padc30[0xc3c - 0xc30];
    u8 fc3c;                   /* 0xc3c */
    u8 padc3d[3];
    VecFx32 fc40;         /* 0xc40 */
};

struct Vec_0202cfb0 { s32 x, y, z; };

struct UnkRes_0202cfb0 {
    s32 val;
    s32 dist;
    UnkObj_0202cfb0 *who;
};

struct UnkObj_0202cfb0 {
    u8 pad0[4];
    Vec_0202cfb0 pos;
    u8 pad10[0x668 - 0x10];
    u32 f668;
    s32 f66c;
    s32 f670;
    u8 *f674;
    u8 pad678[4];
    u8 f67c[0x690 - 0x67c];
    UnkRes_0202cfb0 r690;
    u8 pad69c[0x838 - 0x69c];
    s32 f838;
};

struct Tab3_0202999c { s32 v[3]; };

struct Ent18_0202999c { u32 w[6]; };

struct Vec_0202cf00 { s32 x, y, z; };

struct UnkStruct_0202cf00 {
    s32 f0;
    Vec_0202cf00 v;
    s32 state;
};

struct Prm_01ffd0b0 {
    u8 pad0[0x50];
    fx32 f50;
    fx32 f54;
    fx32 f58;
    s32 f5c;
    s32 f60;
};

#ifdef __cplusplus
extern "C" {
#endif

extern fx32 sMinPowerScale;
extern fx32 sRevLimitStart;
extern const fx32 kSlideRotReturn;
extern const fx32 kSlideRotBlend;
extern const fx32 sFollowTurnRate;
extern u32 data_01ffff24;
extern u32 data_01ffff28;
extern u32 data_01ffff2c;
extern u32 data_01ffff30;
extern u32 data_01ffff34;
extern fx32 sGroundMargin;
extern u32 data_01ffff3c;
extern fx32 sRideHeight;
extern u32 data_01ffff44;
extern const Gear_01ffb00c kGearBaseRevs;
extern const Tab3_0202999c kRocketSpreadAngles;
extern u32 kRivals[];
extern u32 data_020ec3f8[];
extern const MtxFx33 kMtx33Identity;
extern s16 FX_SinCosTable_[];
extern Prm_01ffd0b0 data_02105d50;
extern s32 data_02105dd0[];
extern fx32 data_02105e50;
extern Tune_0202d9c8 data_02105ed0;
extern const char *kVoiceGroups[];
extern u32 data_02105f50[];
extern fx32 sHoverSmoothing;
extern NameHash sEggPartHash;
extern fx32 sMaxHoverHeight;
extern fx32 sRacerCollisionDistance;
extern u8 Racer_vtable[];
extern CharacterInfo kCharacters[];
extern Ent18_0202999c data_02106140[];
extern Ent18_0202999c data_02106144[];
extern char data_02106310[];
extern char data_0210631c[];
extern char data_02106324[];
extern char data_0210632c[];
extern char data_02106334[];
extern char data_0210633c[];
extern char data_0210634c[];
extern char data_02106358[];
extern char data_02106360[];
extern char data_02106368[];
extern char data_02106384[];
extern char data_0210638c[];
extern char data_02106464[];
extern char data_02106484[];
extern char data_0210648c[];
extern char data_0210649c[];
extern char data_021064a8[];
extern char data_021064b0[];
extern char data_021064b8[];
extern char data_021064c0[];
extern char data_021064c4[];
extern char data_021064cc[];
extern char data_021064d8[];
extern char data_021064e0[];
extern char data_021064ec[];
extern char data_02106500[];
extern char data_02106518[];
extern char data_02106528[];
extern char data_02106538[];
extern char data_02106550[];
extern char data_02106558[];
extern char data_02106564[];
extern char data_02106578[];
extern char data_0210658c[];
extern char data_021065a8[];
extern char data_021065b8[];
extern char data_021065c8[];
extern char data_021065d8[];
extern char data_021065e4[];
extern char data_021065ec[];
extern char data_021065f4[];
extern char data_02106604[];
extern char data_02106614[];
extern char data_0210662c[];
extern char data_02106638[];
extern char data_02106644[];
extern char data_02106650[];
extern char data_02106660[];
extern char data_02106674[];
extern char data_02106684[];
extern char data_02106698[];
extern char data_021066a8[];
extern char data_021066b8[];
extern char data_021066c8[];
extern char data_021066d8[];
extern char data_021066f8[];
extern char data_02106704[];
extern char data_02106714[];
extern char data_02106720[];
extern char data_02106734[];
extern char data_02106748[];
extern char data_0210675c[];
extern char data_0210676c[];
extern char data_02106774[];
extern char data_0210678c[];
extern char data_0210679c[];
extern char data_021067a8[];
extern char data_021067b4[];
extern ResourceManager *gResourceManager;
extern G84_01ff90ec sRacerShared;
extern u32 sMaxHoverHeightGuard;
extern u32 sEggPartHashGuard;
extern u32 data_02114db0;
extern u32 sRacerCollisionDistanceGuard;
extern u32 sHoverSmoothingGuard;
extern u32 sModelLightDirectionGuard;
extern VecFx32 sBoostFlameOffsets;
extern VecFx32 data_02114dcc;
extern VecFx32 data_02114dd8;
extern VecFx32 data_02114de4;
extern VecFx32 data_02114df0;
extern VecFx32 data_02114dfc;
extern VecFx32 data_02114e08;
extern VecFx32 data_02114e14;
extern VecFx32 data_02114e20;
extern VecFx32 data_02114e2c;
extern VecFx32 data_02114e38;
extern VecFx32 data_02114e44;
extern VecFx32 data_02114e50;
extern VecFx32 data_02114e5c;
extern VecFx32 data_02114e68;
extern VecFx32 data_02114e74;
extern VecFx32 data_02114e80;
extern VecFx32 data_02114e8c;
extern VecFx32 data_02114e98;
extern VecFx32 data_02114ea4;
extern Track *gTrack;
extern TrackTable *gTrackTable;

void Racer_Update(Racer_01ff90ec_Racer_Update *o);
void Racer_UpdateDriving(Kart_01ffb00c_Racer_UpdateDriving *o, Vec_01ffb00c *out, Mtx33_01ffb00c *mtx);
void Racer_UpdateFollowPath(Obj_01ffced8_Racer_UpdateFollowPath *o, Vec_01ffced8 *out, Mtx33_01ffced8 *mtx);
void Racer_UpdateWallHit(Racer *o);
void Racer_UpdateTrackProgress(Racer *o);
u32 Character_GetRival(u32 a);
u8 *Racer_ctor(u8 *p);
void Racer_InitSounds(Racer *p);
UnkStruct_020261e0_Racer_dtor *Racer_dtor(UnkStruct_020261e0_Racer_dtor *o);
UnkStruct_020264ac_Racer_deletingDtor *Racer_deletingDtor(UnkStruct_020264ac_Racer_deletingDtor *o);
void Racer_CreditRammer(Racer *o, s32 flag);
void Racer_Respawn(Racer_0202688c_Racer_Respawn *r, bool flag);
BOOL Racer_CollideWithRacers(Racer_02026e48_Racer_CollideWithRacers *o, Vec_02026e48 *out);
void Racer_UpdateBodyRoll(UnkStruct_02027104 *self);
void Racer_SetEngineSoundOn(s32 p0, s32 p1);
void Racer_ApplyInputs(void *self, u32 *p1, u8 a2, u8 a3, u8 a4, u8 a5, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10);
void Racer_UpdateLighting(Obj_02027394_Racer_UpdateLighting *o);
void Racer_LoadStats(UnkStruct_02027664 *p);
void Racer_OnRacerCollision(UnkRacer_02027f0c_Racer_OnRacerCollision *o, UnkRacer_02027f0c_Racer_OnRacerCollision *r, const Vec_02027f0c *vel, bool flag);
void Racer_JoltBody(Racer *self);
void Racer_SpinOutFromNormal(UnkRacer_02028634_Racer_SpinOutFromNormal *p, const Vec_02028634 *n, const fx32 *pscale);
void Racer_SpinOutLight(void *o);
void Racer_SpinOutHeavy(void *o);
void Racer_SpinOut(Racer *o, fx32 *p);
void Racer_FlipOut(UnkStruct_02028a4c *self);
void Racer_StartBoost(u8 *p, s32 *a);
void Racer_StartJump(Racer *p, const VecFx32 *a, const VecFx32 *b);
void Racer_PlayPositionVoice(Racer *self, s32 a1);
void Debug_Printf(const char *fmt, ...);
void Racer_PlayAttackVoice(Obj_02028d84 *o, Obj_02028d84 *other);
void Racer_PlayResultVoice(Racer *self, s32 a1);
void Racer_PlayIntroVoice(Racer *p);
void Racer_SetAllStarModel(UnkStruct_020290b0_Racer_SetAllStarModel *p, u8 v);
void Racer_LoadAllStarModel(Obj_0202912c *o);
void Racer_SetDriveState(Obj_02029364_Racer_SetDriveState *o, s32 state);
void Racer_UpdateHoverHeight(Racer *self);
void Racer_SetPickup(Racer *p, s32 mode, BOOL force);
void Racer_SetUnlimitedPickup(s32 p0, s32 p1);
void Racer_ShowPickupEffect(UnkStruct_02029784_Racer_ShowPickupEffect *p, const VecFx32 *v);
void Racer_UpdateRacePosition(Racer *p);
void Racer_EstimateFinishTime(Racer *self, s32 a1);
void Racer_ResetPathNode(s32 p0);
s32 Racer_AddRaceTime(Racer *p, s32 a);
void Racer_SetHitImmunity(s32 p0, s32 p1);
void Racer_UpdatePickup(u8 *o);
void Racer_ActivateAllStar(UnkObj_0202a7d4 *o);
BOOL Racer_IsInvulnerable(Racer *p);
void Racer_CompleteLap(Obj_0202ab14 *o);
s32 Racer_GetCompletedLaps(s32 p0);
s32 Racer_GetPathDistance(s32 p0);
BOOL Racer_IsAheadOnTrack(Racer *a, Racer *b);
BOOL Racer_IsAheadOf(Racer *a, Racer *b);
void Racer_FinishRace(Racer *obj, u8 a1, BOOL a2);
s32 Racer_IsCameraTarget(s32 p0);
void Racer_unk_0202b8a8(void);
void Racer_AnimateModelPart(Unk0202b8ac_Kart_Racer_AnimateModelPart *p, Unk0202b8ac_Hash h, const Unk0202b8ac_V *pos, s32 unused, u16 *rx, u16 *ry, u16 *rz);
void Racer_AnimateEggPart(Racer *p, NameHash h, s32 a2, s32 a3, u16 *out);
void Racer_UpdateGhost(Cam_0202bed8 *p);
s32 Racer_GetGhostData(s32 p0);
s32 Racer_GetGhostDataSize(s32 p0);
void Racer_SetMinimapType(s32 p0, s32 p1);
s32 Racer_IsDisconnected(s32 p0);
void Racer_OnDisconnected(UnkStruct_0202c5c4_Racer_OnDisconnected *p);
void Racer_ApplyNetState(Racer *r, VecFx32 *a, VecFx32 *b, Mtx_0202c660 *m, State_0202c660 *st, s32 d);
void Racer_SetTransform(Racer *o, VecFx32 *pos, Mtx_0202c9cc *m);
void RacerController_SendState(Self_0202ca2c_RacerController_SendState *self);
void Racer_PlayNetAnimation(s32 p0, u8 *p1, s32 p2);
void Racer_WriteFinishState(Racer *o, RacerFinishState *c);
void Racer_ReadFinishState(UnkStruct_0202ce48 *o, RacerFinishState *c);
BOOL Racer_UpdateSoundSource(void *unused, UnkStruct_0202cf00 *s, Vec_0202cf00 *v);
void Racer_UpdateOpponentSound(UnkObj_0202cfb0 *o);
void Racer_UpdateNearestTrap(Racer *o, Trap *p);
void Racer_UpdateStatistics(Racer *o);
void Racer_CreditProjectileHit(Racer *self, Racer *other, Projectile *arg);
void Racer_SetAiChaseLocalRacer(s32 p0);
void Racer_CreateHealthProps(Obj_0202d678_Racer_CreateHealthProps *o);
void Racer_SetHealth(UnkStruct_0202d7a4_Racer_SetHealth *o, s32 mode);
s32 Racer_GetHealth(s32 p0);
void Racer_UpdateHealthProps(Obj_0202d830 *o);
void Racer_UpdateAttachedProps(Obj_0202d9c8 *o);
void Racer_PlaceAtStartPoint(Racer *o);
void Racer_AddTripleShotVictim(s32 p0, s32 p1, s32 p2);
void Racer_RecordTricks(Racer *o);
void Racer_GetTypeHash(u8 *p0);
void __sinit_Racer_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACER_RACER_H */
