#ifndef GAME_CAMERA_CAMERA_H
#define GAME_CAMERA_CAMERA_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Base_0200fdfc Base_0200fdfc;
typedef struct Blk_0201159c Blk_0201159c;
typedef struct Blk_020118b4 Blk_020118b4;
typedef struct C_0200fdfc C_0200fdfc;
typedef struct Cam_02011a5c_PathCamera_Update Cam_02011a5c_PathCamera_Update;
typedef struct Cam_0201218c Cam_0201218c;
typedef struct Cam_ChaseCamera_Update Cam_ChaseCamera_Update;
typedef struct Camera Camera;
typedef struct CameraManager CameraManager;
typedef struct CameraView CameraView;
typedef struct Cfg_0200ffa4 Cfg_0200ffa4;
typedef struct ChaseCamera ChaseCamera;
typedef struct ChaseCameraParams ChaseCameraParams;
typedef struct F_ChaseCamera_Update F_ChaseCamera_Update;
typedef struct Fx Fx;
typedef union MtxFx33 MtxFx33;
typedef union MtxFx44 MtxFx44;
typedef struct Mtx_0201218c Mtx_0201218c;
typedef struct Mtx_02012734 Mtx_02012734;
typedef struct Obj_020103c4_CameraManager_SetCamera Obj_020103c4_CameraManager_SetCamera;
typedef struct Obj_02012734 Obj_02012734;
typedef struct OrbitCamera OrbitCamera;
typedef struct Own_02012734 Own_02012734;
typedef struct PathCamera PathCamera;
typedef struct PathNodeRange PathNodeRange;
typedef struct Q_0200fdfc Q_0200fdfc;
typedef struct Racer Racer;
typedef struct Racer_02012734 Racer_02012734;
typedef struct SVec SVec;
typedef struct SpringFx SpringFx;
typedef struct SpringVec SpringVec;
typedef struct Sub_0201218c Sub_0201218c;
typedef struct TopDownCamera TopDownCamera;
typedef struct UnkStruct_0200fdfc UnkStruct_0200fdfc;
typedef struct UnkStruct_0200ffa4_CameraManager_Update UnkStruct_0200ffa4_CameraManager_Update;
typedef struct UnkStruct_020104f0_ChaseCamera_ctor UnkStruct_020104f0_ChaseCamera_ctor;
typedef struct UnkStruct_0201218c UnkStruct_0201218c;
typedef struct UnkStruct_020123cc_OrbitCamera_Update UnkStruct_020123cc_OrbitCamera_Update;
typedef struct VecFx32 VecFx32;
typedef struct Vec_0200fdfc Vec_0200fdfc;
typedef struct Vec_02011a5c Vec_02011a5c;
typedef struct Vec_02011f3c Vec_02011f3c;
typedef struct Vec_0201218c Vec_0201218c;

typedef enum CameraId {
    CAMERA_CHASE = 0,
    CAMERA_TRACKSIDE = 1,
    CAMERA_TOP_DOWN = 4,
    CAMERA_PATH = 5,
    CAMERA_ORBIT = 6,
    CAMERA_NONE = 7
} CameraId;

typedef enum FSArchiveFlag {
    FS_ARCHIVE_FLAG_LOADED = 2
} FSArchiveFlag;

struct Camera {
    /* 000 */ void *vtable;
    /* 004 */ CameraManager *manager;
};

struct CameraView {
    /* 000 */ VecFx32 eye;
    /* 00c */ VecFx32 at;
    /* 018 */ VecFx32 up;
    /* 024 */ fx32 fov;  /* degrees; multiplied by 47h/1000h = pi/180 before use */
};

struct SpringVec {
    /* 000 */ VecFx32 value;
    /* 00c */ VecFx32 velocity;
};

struct SpringFx {
    /* 000 */ Fx value;
    /* 004 */ Fx velocity;
};

struct PathNodeRange {
    /* 000 */ s32 first;
    /* 004 */ s32 last;
};

struct ChaseCamera {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ void *unk_4;
    /* 008 */ SpringVec up;  /* up vector with lean */
    /* 020 */ SpringVec direction;  /* unit vector from look-at point to eye */
    /* 038 */ SpringFx fov;
    /* 040 */ SpringFx height;  /* along the racer's up axis */
    /* 048 */ SpringFx distance;  /* along the forward axis */
    /* 050 */ SpringFx driftAngle;  /* radians around the up axis, target sDriftAngle */
    /* 058 */ SpringFx lift;  /* extra height, 35.0 when the view is blocked or reversing, else 0 */
    /* 060 */ PathNodeRange liftZones[8];  /* 3 nodes either way of five fixed points; only on the current track */
    /* 0a0 */ s32 liftZoneCount;
    /* 0a4 */ s32 flipAngle;  /* angle index, 0..8000h, step 400h: 180 degree roll */
    /* 0a8 */ Fx allStarPan;  /* 1.0 to 1.0, +0.025 (66h) per frame during the all-star start */
    /* 0ac */ s32 liftFrames;  /* 10 when the eye is less than 1 unit above the racer or in a lift zone */
    /* 0b0 */ u8 needsReset;  /* set by Reset: next Update starts without smoothing */
};

struct ChaseCameraParams {
    /* 000 */ Fx height;  /* on the ground */
    /* 004 */ Fx heightAirborne;
    /* 008 */ Fx allStarHeight;  /* up offset during the all-star start */
    /* 00c */ Fx allStarAtOffset;  /* look-at offset along the camera up vector during the all-star start */
    /* 010 */ Fx atHeight;  /* look-at point, up axis */
    /* 014 */ Fx atForward;  /* look-at point, forward axis */
    /* 018 */ Fx distanceMin;  /* at speed 0 */
    /* 01c */ Fx distanceMax;  /* from speed 10.0 on, and in the air */
    /* 020 */ Fx distanceSpunOut;
    /* 024 */ Fx allStarForward;  /* eye in front of the racer during the all-star start */
};

union MtxFx44 {
    /* 000 */ struct { fx32 _00, _01, _02, _03, _10, _11, _12, _13, _20, _21, _22, _23, _30, _31, _32, _33; };
    /* 000 */ fx32 m[4][4];
    /* 000 */ fx32 a[16];
};

struct OrbitCamera {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ void *unk_4;
    /* 008 */ u8 isSweeping;  /* 1 = automatic turn, ends when yaw reaches 8000h; not set by the constructor */
    /* 009 */ u8 unk_9;
    /* 00a */ u8 pad_a[0x2];
    /* 00c */ s32 yawSpeed;  /* angle index per frame, -3 per frame down to -500, +3 when yaw <= bb80h */
    /* 010 */ s32 pitchSpeed;  /* down to -15, then back up to -1 */
    /* 014 */ fx32 distance;  /* 240 at the start of the sweep, minus 0.1 per frame; manual minimum 120; 100 after construction */
    /* 018 */ MtxFx33 rotation;  /* follows the target rotation; first word abcdefh = not set yet */
    /* 03c */ s32 yaw;  /* angle index 0..ffffh; ffffh at the start of the sweep */
    /* 040 */ s32 pitch;
    /* 044 */ u8 isNarrow;  /* halves the sideways offset; Casino Park easy and Jet Set Radio hard */
};

struct PathCamera {
    /* 000 */ u8 pad_0[0x8];
    /* 008 */ SpringVec up;
    /* 020 */ SpringVec at;  /* three nodes ahead */
    /* 038 */ SpringVec eye;
    /* 050 */ fx32 t;  /* 0..1 between pathNode and the next, +0.1 per frame */
    /* 054 */ s32 pathNode;  /* starts 10 nodes before node 0 */
    /* 058 */ s32 trackSection;
    /* 05c */ u8 needsReset;  /* not set by the constructor */
};

struct SVec {
    /* 000 */ s16 x;
    /* 002 */ s16 y;
    /* 004 */ s16 z;
};

struct TopDownCamera {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ void *unk_4;
};

typedef s64 fx64;

typedef s64 fx64c;

struct Cfg_0200ffa4 {
    u8 pad0[8];
    fx32 f8;
};

struct Vec_0200fdfc {
    fx32 x;
    fx32 y;
    fx32 z;
};

struct Base_0200fdfc {
    void *vt;
    void *owner;
};

struct Q_0200fdfc {
    Base_0200fdfc b;
    Vec_0200fdfc v[6];
    s32 f50;
    s32 f54;
    s32 f58;
};

struct C_0200fdfc {
    Base_0200fdfc b;
    u8 pad8[0xc];
    s32 f14;
    s32 f18;
    u8 pad1c[0x20];
    s32 f3c;
    s32 f40;
    u8 f44;
};

struct UnkStruct_0200fdfc {
    Base_0200fdfc *f0;
    CameraView *f4;
    u8 pad8[8];
    Base_0200fdfc *f10;
    Q_0200fdfc *f14;
    C_0200fdfc *f18;
    Base_0200fdfc *f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    u8 pad50[0x30];
    u8 f80;
    u8 pad81[3];
    s32 f84;
    s32 f88;
};

struct Blk_0201159c { s32 w[9]; };

struct Blk_020118b4 { s32 w[6]; };

struct Vec_0201218c {
    fx32 x, y, z;
};

struct Mtx_0201218c {
    Vec_0201218c r[3];
};

struct Cam_0201218c {
    u8 pad0[4];
    Vec_0201218c pos;
    Mtx_0201218c mtx;
};

struct Sub_0201218c {
    u8 pad0[0x24];
    Cam_0201218c *f24;
};

struct UnkStruct_0201218c {
    u8 pad0[4];
    Sub_0201218c *f4;
};

struct Mtx_02012734 { VecFx32 r[3]; };

struct Racer_02012734 {
    u8 pad0[4];
    VecFx32 f4;
    Mtx_02012734 mtx;
    u8 pad34[0xb50 - 0x34];
    s32 fb50;
};

struct Own_02012734 {
    u8 pad0[0x24];
    Racer_02012734 *f24;
};

struct Obj_02012734 {
    u8 pad0[4];
    Own_02012734 *f4;
    u8 f8;
    u8 f9;
    u8 padA[2];
    s32 fc;
    s32 f10;
    fx32 f14;
    fx32 f18;
    s32 f1c;
    fx32 f20;
    fx32 f24;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 kAiAiAllStarLeanFactor;
extern s32 kChaseLeanFactor;
extern s32 kAllStarPanDistance;
extern Cfg_0200ffa4 data_02103ff4;
extern s32 kChaseEntityEyeForward;
extern s32 kChaseDistancePerSpeed;
extern s32 kLookBehindAtUpScale;
extern s32 kLookBehindAtForwardScale;
extern s32 kChaseEntityAtUp;
extern fx32 sPathCameraHeight;
extern s32 kDriftAngleDamping;
extern s32 kDriftAngleStiffness;
extern u8 PathCamera_vtable[];
extern u8 TracksideCamera_vtable[];
extern u8 OrbitCamera_vtable[];
extern u8 TopDownCamera_vtable[];
extern u8 ChaseCamera_vtable[];
extern char data_021040cc[];
extern u32 sPathCameraHeightGuard;
extern u32 sDriftAngleGuard;
extern s32 sChaseCameraParams[];
extern s32 data_021146ec[];
extern s32 data_0211476c[];
extern s32 data_021147ec[];
extern s32 data_0211486c[];
extern s32 data_021148ec[];
extern s32 data_0211496c[];

void Fx_ctorRaw_Camera(u8 *p0, s32 p1);
void Vec_ctor_Camera(void);
void Fx_ctor_Camera(void);
void Fx_ctorValue_Camera(u8 *p0, s32 p1);
UnkStruct_0200fdfc *CameraManager_ctor(UnkStruct_0200fdfc *o);
void Fx_ctorCopy_Camera(u8 *p0, u8 *p1);
void **CameraManager_dtor(void **p);
void CameraManager_Update(UnkStruct_0200ffa4_CameraManager_Update *o);
BOOL Fx_IsGreater_Camera(const s32 *a, const s32 *b);
void Fx_Assign_Camera(u8 *p0, u8 *p1);
s32 Vec_Normalize_Camera(s32 p0);
VecFx32 *Vec_AddAssign_Camera(VecFx32 *a, const VecFx32 *b);
s32 Fx_GetRaw_Camera(u8 *p0);
s32 Fx_MulAssignRaw_Camera(u8 *p0, s32 p1);
void Fx_AddAssign_Camera(u8 *p0, u8 *p1);
void Fx_Mul_Camera(u8 *p0, u8 *p1, u8 *p2);
void Vec_Assign_Camera(VecFx32 *d, const VecFx32 *s);
void SpringFx_GetValue(u8 *p0, u8 *p1);
void SpringFx_Update(u8 *p0, u8 *p1, u8 *p2, u8 *p3);
void Fx_Sub_Camera(u8 *p0, u8 *p1, u8 *p2);
void Fx_Add_Camera(u8 *p0, u8 *p1, u8 *p2);
void Fx_MulConst_Camera(u8 *p0, u8 *p1, u8 *p2);
s32 Fx_MulAssign_Camera(u8 *p0, u8 *p1);
void CameraManager_SetCamera(Obj_020103c4_CameraManager_SetCamera *o, s32 id, s32 v);
void Camera_Reset(void);
void SpringFx_Set(u8 *p0, u8 *p1, u8 *p2);
void CameraManager_SetTarget(u8 *p0, s32 p1);
s32 CameraManager_GetTrackSection(u8 *p0);
s32 Camera_GetTrackSection(void);
void CameraManager_ResetCurrent(u8 *p0);
void Vec_ctorAll_Camera(u8 *p0, s32 p1);
void Fx_SetValue_Camera(u8 *p0, s32 p1);
UnkStruct_020104f0_ChaseCamera_ctor *ChaseCamera_ctor(UnkStruct_020104f0_ChaseCamera_ctor *self);
void SpringVec_ctor(u8 *p0, u8 *p1, u8 *p2);
void Vec_ctorCopy_Camera(VecFx32 *d, const VecFx32 *s);
void ChaseCamera_Update(Cam_ChaseCamera_Update *cam, VecFx32 *a1, VecFx32 *a2, VecFx32 *a3, F_ChaseCamera_Update *a4);
s32 CameraManager_GetTarget(u8 *p0);
s32 Entity_GetRotation(s32 p0);
s32 NameHash_IsNotEqual_Camera(u8 *p0, u8 *p1);
s32 NameHash_ctor_Camera(u8 *p0, const s8 *p1);
s32 Entity_GetPosition(s32 p0);
s32 Mtx33_GetForward_Camera(s32 p0);
s32 Mtx33_GetUp_Camera(s32 p0);
s32 Racer_GetCharacter(s32 p0);
s32 Racer_GetPathNode(s32 p0);
Blk_0201159c *Mtx33_ctorCopy_Camera(Blk_0201159c *d, const Blk_0201159c *s);
s32 Vehicle_GetBodyRotation(s32 p0);
s32 Racer_GetVisualRotation(s32 p0);
void Fx_SetRaw_Camera(u8 *p0, s32 p1);
BOOL Racer_IsAllStarActive(u8 *p);
s32 Racer_GetTotalTurnRate(s32 p0);
void Racer_GetSpeed(u8 *p0, s32 p1);
s32 Vec_AsConstVecFx32_Camera(s32 p0);
void Fx_Sin_Camera(s32 *out, const s32 *ang);
s32 FX_SinIdx_Camera(s32 p0);
void Fx_Cos_Camera(s32 *out, const s32 *ang);
s32 FX_CosIdx_Camera(s32 p0);
s32 Vec_AsVecFx32_Camera(s32 p0);
s32 Racer_IsLookingBehind(s32 p0, s32 p1);
BOOL Racer_IsViewFlipped(u8 *p);
BOOL Fx_IsLess_Camera(const s32 *a, const s32 *b);
void Fx_AddAngle_Camera(u8 *p0, s32 p1);
BOOL Fx_IsAngleGreater_Camera(const s32 *a, const s32 *b);
void Fx_SubAngle_Camera(u8 *p0, s32 p1);
void Fx_Negate_Camera(u8 *p0, u8 *p1);
s32 Racer_IsOnGround(s32 p0);
s32 Racer_IsSpunOut(s32 p0);
s32 Racer_UsesSurfaceGravity(s32 p0, s32 p1);
BOOL Racer_IsStartingAllStar(u8 *p);
s32 Mtx33_GetRight_Camera(s32 p0);
void Fx_AddRaw_Camera(u8 *p0, s32 p1);
BOOL Racer_IsDriftingOrRecovering(Racer *s);
s32 Fx_IsNotEqual_Camera(u8 *p0, u8 *p1);
BOOL Vec_IsNonZero_Camera(const VecFx32 *v);
s32 Racer_GetVelocity(s32 p0);
s32 Vec_Dot_Camera(s32 p0, s32 p1, s32 p2);
void Vec_GetNormalized_Camera(VecFx32 *d, const VecFx32 *s);
s32 Racer_IsReversing(s32 p0, s32 p1);
void Vec_Negate_Camera(VecFx32 *d, const VecFx32 *s);
void CameraManager_GetEye(u8 *p0, u8 *p1);
s32 Vec_GetLength_Camera(s32 p0, s32 p1, s32 p2);
BOOL Racer_IsInAllStarTransition(u8 *p);
s32 Racer_GetDriveState(s32 p0);
s32 Racer_GetInitialBoostTimer(s32 p0);
void SpringVec_Assign(Blk_020118b4 *d, const Blk_020118b4 *s);
void SpringVec_Update(SpringVec *o, const VecFx32 *tgt, const fx32 *k, fx32 *damp);
void SpringVec_GetValue(u8 *p0, u8 *p1);
void SpringVec_Set(u8 *p0, u8 *p1, u8 *p2);
void PathCamera_Update(Cam_02011a5c_PathCamera_Update *c, Vec_02011a5c *o0, Vec_02011a5c *o1, Vec_02011a5c *o2, fx32 *o3);
BOOL PathCamera_GetSplinePoint(PathCamera *c, s32 idx, s32 flag, Vec_02011f3c *out);
void TopDownCamera_Update(UnkStruct_0201218c *self, Vec_0201218c *eye, Vec_0201218c *at, Vec_0201218c *dir, fx32 *out);
void OrbitCamera_StartIntro(OrbitCamera *p);
void OrbitCamera_Update(UnkStruct_020123cc_OrbitCamera_Update *o, VecFx32 *pos, VecFx32 *at, VecFx32 *up, fx32 *fov);
void TracksideCamera_Update(Obj_02012734 *o, VecFx32 *outA, VecFx32 *pos, VecFx32 *outC, fx32 *outD);
s32 TracksideCamera_FindNearest(void *unused, s32 idx, u8 flag);
s32 TracksideCamera_GetTrackSection(u8 *p0);
void TracksideCamera_Reset(u8 *p0);
void PathCamera_Reset(s32 p0);
s32 PathCamera_GetTrackSection(u8 *p0);
void ChaseCamera_Reset(s32 p0);
void __sinit_Camera_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CAMERA_CAMERA_H */
