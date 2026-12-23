#ifndef GAME_RACE_RACE_H
#define GAME_RACE_RACE_H

#include <nitro/types.h>
#include "base.h"
#include "game/Track/TrackTable.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct BoostPad BoostPad;
typedef struct CameraManager CameraManager;
typedef struct FriendKeyMessage FriendKeyMessage;
typedef struct GameMode GameMode;
typedef struct Hud Hud;
typedef struct MissionEndMessages MissionEndMessages;
typedef struct Model Model;
typedef union MtxFx33 MtxFx33;
typedef struct NetErrorMenu NetErrorMenu;
typedef struct Obj_020316f4_Race_Update Obj_020316f4_Race_Update;
typedef struct PathSegment PathSegment;
typedef struct PauseMenu PauseMenu;
typedef struct Pickup Pickup;
typedef struct Race Race;
typedef struct Racer Racer;
typedef struct ResultsPanel ResultsPanel;
typedef struct Scene_02030384_Race_Init Scene_02030384_Race_Init;
typedef struct Self_02030ee4_Race_UpdatePause Self_02030ee4_Race_UpdatePause;
typedef struct Statics_020eb454 Statics_020eb454;
typedef struct TrackCameraPoint TrackCameraPoint;
typedef struct TrackInfo TrackInfo;
typedef struct TrackInfoMapEntry TrackInfoMapEntry;
typedef struct TrackNameMapEntry TrackNameMapEntry;
typedef struct TrapAssets TrapAssets;
typedef struct TrapSounds TrapSounds;
typedef struct UnkMsg_02032050 UnkMsg_02032050;
typedef struct UnkObj60_02031398 UnkObj60_02031398;
typedef struct UnkStruct_0202fcf0_Race_ctor UnkStruct_0202fcf0_Race_ctor;
typedef struct UnkStruct_02030c44_Race_SetState UnkStruct_02030c44_Race_SetState;
typedef struct UnkStruct_02030cd8_Race_Shutdown UnkStruct_02030cd8_Race_Shutdown;
typedef struct UnkStruct_020312bc_Race_UpdateTimer UnkStruct_020312bc_Race_UpdateTimer;
typedef struct UnkStruct_02031398 UnkStruct_02031398;
typedef struct VecFx32 VecFx32;
typedef struct WeatherParticles WeatherParticles;

typedef enum RaceState {
    RACE_STATE_WAIT_NET = 0,
    RACE_STATE_COUNTDOWN = 1,
    RACE_STATE_RACING = 2,
    RACE_STATE_FINISHED = 3
} RaceState;

typedef enum NetWarning {
    NET_WARNING_NONE = 0,
    NET_WARNING_WAITING = 1,
    NET_WARNING_PLAYER_LEFT = 2,
    NET_WARNING_ALL_PLAYERS_LEFT = 3,
    NET_WARNING_DISCONNECTED = 4,
    NET_WARNING_COMMUNICATION_ERROR = 5
} NetWarning;

typedef enum PathZone {
    PATH_ZONE_NONE = 0,
    PATH_ZONE_GREEN = 1,
    PATH_ZONE_YELLOW = 2,
    PATH_ZONE_RED = 3,
    PATH_ZONE_RANDOM = 4,
    PATH_ZONE_ORDERED = 5,
    PATH_ZONE_CLEAR = 6
} PathZone;

typedef enum TrapType {
    TRAP_TYPE_POPUP = 0,
    TRAP_TYPE_ENEMY = 1,
    TRAP_TYPE_OBSTACLE = 2,
    TRAP_TYPE_SPRING = 3
} TrapType;

typedef enum TrapKind {
    TRAP_KIND_EGG = 0,
    TRAP_KIND_CROW = 1,
    TRAP_KIND_CRAB = 2,
    TRAP_KIND_CHOPPER_FISH = 3,
    TRAP_KIND_SPRING = 4,
    TRAP_KIND_BUMPER = 5,
    TRAP_KIND_LEFT_FLIPPER = 6,
    TRAP_KIND_RIGHT_FLIPPER = 7,
    TRAP_KIND_ROBOT = 8,
    TRAP_KIND_SENTRY_GUN = 9,
    TRAP_KIND_ZOMBIE1 = 10,
    TRAP_KIND_ZOMBIE2 = 11,
    TRAP_KIND_RUDIE = 12,
    TRAP_KIND_POLICE = 13,
    TRAP_KIND_SPEAKER = 14,
    TRAP_KIND_SPEAKER2 = 15,
    TRAP_KIND_BALLOON = 16,
    TRAP_KIND_BALLOON2 = 17,
    TRAP_KIND_BANANA = 18,
    TRAP_KIND_MONKEY_BALL = 19,
    TRAP_KIND_POT = 20,
    TRAP_KIND_POT2 = 21,
    TRAP_KIND_NONE = 22
} TrapKind;

typedef enum TrapEnemyState {
    TRAP_ENEMY_STILL = 0,
    TRAP_ENEMY_TURNING = 1,
    TRAP_ENEMY_WALKING = 2,
    TRAP_ENEMY_TURRET = 3
} TrapEnemyState;

struct PathSegment {
    /* 000 */ s32 start;
    /* 004 */ s32 count;
};

struct TrackCameraPoint {
    /* 000 */ VecFx32 position;
    /* 00c */ s32 pathNode;  /* nearest node */
    /* 010 */ u8 isTourCamera;  /* used by the intro tour; the others follow the racer */
};

struct Race {
    /* 000 */ void *unk_0;
    /* 004 */ Model *skydome;  /* callbacks Race_BeginSkydomeDraw / _EndSkydomeDraw */
    /* 008 */ void *unk_8;
    /* 00c */ VecFx32 skydomePos;
    /* 018 */ MtxFx33 skydomeRot;
    /* 03c */ VecFx32 skydomeScale;  /* 24e.0 for theme 4, else 258.0 (hex) */
    /* 048 */ CameraManager *cameras;
    /* 04c */ Hud *hud;
    /* 050 */ PauseMenu *pauseMenu;
    /* 054 */ NetErrorMenu *netErrorMenu;  /* NULL offline */
    /* 058 */ ResultsPanel *resultsPanel;
    /* 05c */ MissionEndMessages *endMessages;
    /* 060 */ GameMode *mode;
    /* 064 */ s32 boostPadCount;
    /* 068 */ BoostPad *boostPads[64];
    /* 168 */ s32 pickupCount;
    /* 16c */ Pickup *pickups[64];
    /* 26c */ s32 cameraPointCount;
    /* 270 */ s32 tourPointCount;
    /* 274 */ TrackCameraPoint cameraPoints[64];
    /* 774 */ s32 racerCount;
    /* 778 */ s32 modeId;  /* copy of GameData+b08 */
    /* 77c */ s32 state;  /* RaceState */
    /* 780 */ s32 countdownFrames;  /* starts at b4 */
    /* 784 */ u8 introPlaying;
    /* 785 */ u8 someoneFinished;  /* set by the mode updates when the first racer is done */
    /* 786 */ u8 pad_786[0x2];
    /* 788 */ s32 demoCameraFrames;
    /* 78c */ u8 paused;
    /* 78d */ u8 pauseAllowed;
    /* 78e */ u8 netMenuOpen;
    /* 78f */ u8 messagePause;  /* pause made by the tutorial popup */
    /* 790 */ s32 pausedByPlayer;  /* net player, -1 = none */
    /* 794 */ u8 canStopWorld;  /* own pause menu may stop the race (no link) */
    /* 795 */ u8 pad_795[0x3];
    /* 798 */ u32 netStartFrame;  /* start or resume frame, network time */
    /* 79c */ u32 waitStartFrame;
    /* 7a0 */ u32 allLoadedFrame;
    /* 7a4 */ u8 restoreHudAfterMenu;
    /* 7a5 */ u8 pad_7a5[0x3];
    /* 7a8 */ s32 playTimeFrames;  /* each 60 add one second to SaveData+5c */
    /* 7ac */ u32 resultMask;  /* net players whose result has arrived */
    /* 7b0 */ s32 netWarning;  /* NetWarning */
    /* 7b4 */ u32 netWarningFrame;
    /* 7b8 */ u32 unk_7b8[3];
    /* 7c4 */ s32 timer;  /* +7c4 frames left */
    /* 7c8 */ u8 timerRunsAfterFinish;
    /* 7c9 */ u8 pad_7c9[0x3];
    /* 7cc */ u32 timerEndFrame;  /* network time */
    /* 7d0 */ VecFx32 startPositions[4];  /* from TriggerLocator P1Start..P4Start */
    /* 800 */ MtxFx33 startRotations[4];
    /* 890 */ u8 hasStartPositions;
};

struct TrackInfoMapEntry {
    /* 000 */ u32 key;
    /* 004 */ TrackInfo info;
};

struct TrackNameMapEntry {
    /* 000 */ u32 nameHash;
    /* 004 */ s32 theme;
    /* 008 */ s32 difficulty;
};

struct TrapAssets {
    /* 000 */ const char *model;
    /* 004 */ u32 idleAnim;
    /* 008 */ u32 attackAnim;
    /* 00c */ u32 destroyedAnim;
};

struct TrapSounds {
    /* 000 */ u32 destroy;
    /* 004 */ u32 hit;
    /* 008 */ u32 shoot;
    /* 00c */ u32 startWalk;
    /* 010 */ u32 stopWalk;
    /* 014 */ u32 jump;
    /* 018 */ u32 land;
};

struct Statics_020eb454 {
    fx32 pi, two, degToRad, full;
};

struct UnkMsg_02032050 {
    u32 lo : 8;
    u32 val : 4;
    u32 hi : 20;
    s32 type;
};

struct UnkObj60_02031398 {
    void (**vt)(struct UnkObj60_02031398 *);
};

struct UnkStruct_02031398 {
    u8 pad0[0x60];
    UnkObj60_02031398 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    u8 pad778[0x7c4 - 0x778];
    u32 f7c4;
    u8 pad7c8[4];
    u32 f7cc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 Firework_vtable[];
extern u8 JumpLauncher_vtable[];
extern u8 JumpTarget_vtable[];
extern u8 LevelProperties_vtable[];
extern u8 PointLight_vtable[];
extern u8 DirectionalLight_vtable[];
extern u8 RaceMode_vtable[];
extern u8 TimeTrialMode_vtable[];
extern u8 NetRaceMode_vtable[];
extern Statics_020eb454 sAngleConstants_Race;
extern u32 kPlayerDisconnectedTexts[];
extern char data_02106c58[];
extern char data_02106c60[];
extern char data_02106c68[];
extern char data_02106c70[];
extern char data_02106c78[];
extern char data_02106c80[];
extern char data_02106c88[];
extern char data_02106c90[];
extern char data_02106c9c[];
extern char data_02106ca8[];
extern char data_02106cb4[];
extern char data_02106cc0[];
extern char data_02106ccc[];
extern char data_02106cd8[];
extern char data_02106ce4[];
extern char data_02106cf4[];
extern char data_02106d04[];
extern char data_02106d14[];
extern u8 Race_vtable[];
extern char data_02106d34[];
extern char data_02106d48[];
extern char data_02106d5c[];
extern char data_02106d64[];
extern char data_02106d6c[];
extern char data_02106d74[];
extern u8 TriggerLocator_vtable[];
extern u32 sLastTimerBeep;
extern WeatherParticles *sWeatherParticles;
extern u8 *data_027e0060;

UnkStruct_0202fcf0_Race_ctor *Race_ctor(UnkStruct_0202fcf0_Race_ctor *p);
void Race_dtor(void);
s32 Race_deletingDtor(s32 p0);
void Race_RegisterEntityTypes(void);
void Track_Create(void);
void Racer_Create(void);
s32 Prop_Create(void);
s32 Projectile_Create(void);
s32 Pickup_Create(void);
s32 BoostPad_Create(void);
s32 ReplayCamera_Create(void);
s32 PointLight_Create(void);
s32 DirectionalLight_Create(void);
s32 Debris_Create(void);
s32 LevelProperties_Create(void);
s32 TriggerLocator_Create(void);
s32 Gate_Create(void);
s32 Trap_Create(void);
s32 JumpLauncher_Create(void);
s32 JumpTarget_Create(void);
s32 Collectible_Create(void);
s32 MissionEndMarker_Create(void);
s32 Firework_Create(void);
s32 ASFXProp_Create(void);
s32 Race_CountNotEliminated(Race *o);
s32 Race_CountNotFinished(Race *o);
BOOL Race_IsBeforeStart(Race *p);
void Race_Init(Scene_02030384_Race_Init *o);
void Race_SetState(UnkStruct_02030c44_Race_SetState *o, s32 mode);
void Race_Shutdown(UnkStruct_02030cd8_Race_Shutdown *o);
void Race_AddBoostPad(u8 *p0, s32 p1);
void Race_AddPickup(s32 p0, s32 p1);
void Race_AddCameraPoint(Race *o, VecFx32 *v, BOOL flag);
void Race_SetMessagePause(Race *o, u8 v);
void Race_UpdatePause(Self_02030ee4_Race_UpdatePause *self);
void Race_UpdateTimer(UnkStruct_020312bc_Race_UpdateTimer *p);
void Race_UpdateNetTimer(UnkStruct_02031398 *o);
void Race_UpdateNetErrors(Race *o);
void Race_Update(Obj_020316f4_Race_Update *o);
BOOL Race_BeginSkydomeDraw(void);
s32 Race_EndSkydomeDraw(void);
Racer *Race_FindRacerByNetPlayer(Race *o, s32 id);
Racer *Race_GetLocalRacer(Race *o);
void Race_ScheduleNetStart(Race *o, s32 t);
s32 Race_CountStillRacing(Race *o);
void Race_SetTimer(s32 p0, s32 p1, s32 p2);
s32 Race_GetTimer(s32 p0);
void Race_SendRacerResult(Race *o, Racer *r);
s32 Race_HasAllRacerResults(s32 p0);
void Race_OnNetStateChanged(void *unused, UnkMsg_02032050 *m);
void Race_OnNetMessage(void *unused, FriendKeyMessage *m);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACE_RACE_H */
