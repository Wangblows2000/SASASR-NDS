#ifndef GAME_NETWORK_NETCONTROLLER_H
#define GAME_NETWORK_NETCONTROLLER_H

#include <nitro/types.h>
#include "base.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AiDifficultyParams AiDifficultyParams;
typedef struct Cfg_0201c668 Cfg_0201c668;
typedef struct Ent_0201c668_NetInterpolator_GetPosition Ent_0201c668_NetInterpolator_GetPosition;
typedef union MtxFx33 MtxFx33;
typedef struct NetController NetController;
typedef struct NetInterpolator NetInterpolator;
typedef struct NetSnapshot NetSnapshot;
typedef struct Obj_0201be88_NetInterpolator_AddSample Obj_0201be88_NetInterpolator_AddSample;
typedef struct PathLink PathLink;
typedef struct Pkt_w79 Pkt_w79;
typedef struct Racer Racer;
typedef struct RacerState RacerState;
typedef struct RacerStateEntry RacerStateEntry;
typedef struct RecA_w79 RecA_w79;
typedef struct RecB_w79 RecB_w79;
typedef struct Rec_w79 Rec_w79;
typedef struct Src_0201be88_NetInterpolator_AddSample Src_0201be88_NetInterpolator_AddSample;
typedef struct Sub_0201ba44 Sub_0201ba44;
typedef struct UnkStruct_0201b280 UnkStruct_0201b280;
typedef struct VecFx32 VecFx32;
typedef struct Vec_0201c668 Vec_0201c668;

typedef enum PathNodeAttribute {
    PATH_BEND_LEFT = 1,
    PATH_BEND_RIGHT = 2,
    PATH_HAS_LINK = 8
} PathNodeAttribute;

typedef enum GateSize {
    GATE_NORMAL = 0,
    GATE_SMALL = 1,
    GATE_LARGE = 2
} GateSize;

typedef enum GateColour {
    GATE_GREEN = 0,
    GATE_YELLOW = 1,
    GATE_RED = 2
} GateColour;

typedef enum AiFlags {
    AI_CUT_BENDS = 1,
    AI_AVOID_NEAREST = 2,
    AI_KEEP_SIDE_A = 4,
    AI_KEEP_SIDE_B = 8,
    AI_RUBBER_BAND = 16,
    AI_RUBBER_BAND_AHEAD = 32,
    AI_RELATIVE_TO_RACER0 = 64,
    AI_STRONG_DRIFT = 128
} AiFlags;

struct AiDifficultyParams {
    /* 000 */ fx32 maxAngle;  /* 1.25 */
    /* 004 */ fx32 accelerateAngle;  /* 0.4 */
    /* 008 */ fx32 brakeAngle;  /* 0.8 */
    /* 00c */ fx32 driftAngle;  /* 0.3, 0.25, 0.2 */
    /* 010 */ fx32 steerGain;  /* 2.0 */
    /* 014 */ s32 boostPadChance;  /* percent 40, 60, 80 */
    /* 018 */ s32 pickupChance;  /* percent 40, 60, 80 */
    /* 01c */ s32 trickChance;  /* percent 5, 10, 20 */
};

struct RacerStateEntry {
    /* 000 */ s32 time;  /* 1 empty */
    /* 004 */ u32 isPredicted : 1;
    /* 008 */ RacerState state;
};

struct NetController {
    /* 000 */ void *vtable;
    /* 004 */ Racer *racer;
    /* 008 */ VecFx32 prevPos;
    /* 014 */ VecFx32 prevVelocity;
    /* 020 */ MtxFx33 prevRotation;
    /* 044 */ RacerStateEntry entries[30];
    /* 83c */ RacerStateEntry *sorted[30];  /* oldest first */
    /* 8b4 */ s32 predictTimer;  /* frames until the next predicted state may be added, 4 */
    /* 8b8 */ s32 packetInterval;  /* mean of the last 4 gaps, starts at 0x10 */
    /* 8bc */ u8 unk_8bc;  /* true on track theme 2, difficulty 0 */
    /* 8bd */ u8 pad_8bd[0x3];
    /* 8c0 */ NetInterpolator *interpolator;
};

struct NetSnapshot {
    /* 000 */ VecFx32 pos;
    /* 00c */ VecFx32 velocity;
    /* 018 */ VecFx32 acceleration;
    /* 024 */ s32 quaternion[4];
    /* 034 */ s32 time;
    /* 038 */ fx32 weight;
    /* 03c */ fx32 startWeight;
    /* 040 */ s32 startTime;
    /* 044 */ MtxFx33 rotation;
};

struct NetInterpolator {
    /* 000 */ NetController *controller;
    /* 004 */ s32 lastTime;
    /* 008 */ s32 repeatCount;
    /* 00c */ NetSnapshot snapshots[3];  /* 0c, 74, dc; the third fades out */
    /* 144 */ s32 sampleWindow;  /* 12 */
    /* 148 */ s32 sampleCount;
    /* 14c */ s32 windowStart;
    /* 150 */ fx32 weightRate;  /* 0x100 per frame */
    /* 154 */ u8 justReset;
};

struct PathLink {
    /* 000 */ s32 from;
    /* 004 */ s32 to;
};

struct RecA_w79 {
    u32 a0 : 5;
    u32 a5 : 6;
    u32 a11 : 2;
    u32 a13 : 5;
    u32 a18 : 2;
    u32 a20 : 2;
    u32 a22 : 2;
    u32 a24 : 5;
    u32 a29 : 1;
    u32 a30 : 1;
    u32 a31 : 1;
};

struct RecB_w79 {
    u32 b0 : 9;
    u32 b9 : 1;
    u32 b10 : 1;
    u32 b11 : 1;
    u32 b12 : 1;
    u32 b13 : 1;
    u32 b14 : 1;
    u32 b15 : 17;
};

/* wire record (packet body) */
struct Rec_w79 {
    s32 time;
    VecFx32 pos;   /* 0x04 */
    VecFx32 vel;   /* 0x10 */
    VecFx32 rot;   /* 0x1c */
    u16 q[6];      /* 0x28 packed quaternion */
    RecA_w79 fa;   /* 0x34 */
    RecB_w79 fb;   /* 0x38 */
};

struct Pkt_w79 {
    u32 hdr;
    Rec_w79 r;
    u32 pad;
};

struct Cfg_0201c668 {
    fx32 f0;
    u8 pad4[4];
    fx32 f8;
    u8 padc[0x14 - 0xc];
    fx32 f14;
};

struct Sub_0201ba44 {
    NetController *h;
    s32 lastT;
    s32 cnt;
    NetSnapshot cur;   /* 0x0c */
    NetSnapshot a;     /* 0x74 */
    NetSnapshot b;     /* 0xdc */
    s32 f144;
    s32 f148;
    s32 f14c;
    s32 f150;
    u8 f154;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Cfg_0201c668 kNetInterpolatorTuning;
extern u8 NetController_vtable[];

void NetController_OnPacket(s32 p0, u8 *p1);
UnkStruct_0201b280 *NetController_ctor(UnkStruct_0201b280 *p, u8 *a1);
s32 NetController_dtor(u8 *p0);
s32 NetController_deletingDtor(u8 *p0);
void NetController_AddPredictedState(NetController *o);
void GameMode_WriteRacerState(void);
void GameMode_ReadRacerState(void);
void NetController_Update(NetController *o);
void NetInterpolator_Update(Sub_0201ba44 *p);
void NetInterpolator_UpdateWeights(NetInterpolator *p, int n);
void NetInterpolator_AddSample(Obj_0201be88_NetInterpolator_AddSample *o, s32 time, u8 ext, const Src_0201be88_NetInterpolator_AddSample *src);
void NetInterpolator_GetPosition(Vec_0201c668 *out, Ent_0201c668_NetInterpolator_GetPosition *tab, s32 t, BOOL useAcc);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETCONTROLLER_H */
