#ifndef GAME_PHYSICS_VEHICLE_H
#define GAME_PHYSICS_VEHICLE_H

#include <nitro/types.h>
#include "base.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Model Model;
typedef union MtxFx33 MtxFx33;
typedef struct Obj_02018784_Vehicle_ctor Obj_02018784_Vehicle_ctor;
typedef struct RayHit RayHit;
typedef struct TrackRay TrackRay;
typedef struct VecFx32 VecFx32;
typedef struct Vehicle Vehicle;

typedef enum VehicleType {
    VEHICLE_FLYER = 1,
    VEHICLE_CAR = 2,
    VEHICLE_BIKE = 3
} VehicleType;

struct TrackRay {
    /* 000 */ VecFx32 pos;
    /* 00c */ VecFx32 dir;
    /* 018 */ s32 surfaceMask;
    /* 01c */ fx32 length;
    /* 020 */ s32 retryInterval;  /* calls between two full queries while nothing is hit */
    /* 024 */ u8 hit;
    /* 025 */ u8 isFresh;  /* 1 = result is from a full query, 0 = from the cached triangle */
    /* 026 */ u8 pad_26[0x2];
    /* 028 */ RayHit result;
    /* 050 */ VecFx32 v0;  /* cached triangle, grown by about 1.0 (track units >> 3) */
    /* 05c */ VecFx32 e1;
    /* 068 */ VecFx32 e2;
    /* 074 */ s32 timer;
};

struct Vehicle {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ VecFx32 pos;  /* Entity */
    /* 010 */ MtxFx33 rot;  /* Entity */
    /* 034 */ VecFx32 scale;  /* Entity */
    /* 040 */ struct Model *model;  /* Entity */
    /* 044 */ u8 pad_44[0x8];
    /* 04c */ struct ShadowModel *shadow;
    /* 050 */ VecFx32 bodyPos;
    /* 05c */ VecFx32 prevBodyPos;
    /* 068 */ VecFx32 wallTips[4];  /* end points of the wall probes, world space */
    /* 098 */ VecFx32 wallRoots[4];  /* start points of the probes, world space */
    /* 0c8 */ VecFx32 lastSweptPos;  /* start of the swept ray made every 4th call */
    /* 0d4 */ u8 forceProbe;
    /* 0d5 */ u8 oddFrame;  /* selects the wall probes 0,1 or 2,3 */
    /* 0d6 */ u8 pad_d6[0x2];
    /* 0d8 */ MtxFx33 bodyRot;
    /* 0fc */ MtxFx33 groundRot;
    /* 120 */ u8 onGround;
    /* 121 */ u8 justLanded;
    /* 122 */ u8 pad_122[0x2];
    /* 124 */ s32 airTime;
    /* 128 */ s32 groundTime;
    /* 12c */ VecFx32 wallNormal;
    /* 138 */ u8 isBlocked;  /* swept ray hit something between two positions */
    /* 139 */ u8 pad_139[0x3];
    /* 13c */ s32 wallHitMask;  /* bit n = probe n */
    /* 140 */ u8 pad_140[0x4];
    /* 144 */ s32 wheelIndex;  /* 0..3, the wheel ray cast in this frame */
    /* 148 */ VecFx32 wheelNormals[4];
    /* 178 */ VecFx32 wheelOffsets[4];
    /* 1a8 */ TrackRay groundRay;
    /* 220 */ TrackRay wheelRays[4];
    /* 400 */ TrackRay wallRays[5];  /* 0..3 probes, 4 swept ray */
};

#ifdef __cplusplus
extern "C" {
#endif

extern const fx32 kWheelNormalWeight;
extern u8 Vehicle_vtable[];

Obj_02018784_Vehicle_ctor *Vehicle_ctor(Obj_02018784_Vehicle_ctor *o);
void Vehicle_ResetMotion(Vehicle *p);
s32 Vehicle_dtor(s32 p0);
s32 Vehicle_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PHYSICS_VEHICLE_H */
