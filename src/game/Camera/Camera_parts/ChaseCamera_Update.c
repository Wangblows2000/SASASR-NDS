// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct Fx Fx;
typedef struct M M;
typedef struct SpringFx SpringFx;
typedef struct SpringVec SpringVec;
typedef struct VecFx32 VecFx32;

typedef s32 fx32;

struct VecFx32 {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

struct SpringVec {
    /* 000 */ VecFx32 value;
    /* 00c */ VecFx32 velocity;
};

struct Fx {
    /* 000 */ fx32 value;
};

struct SpringFx {
    /* 000 */ Fx value;
    /* 004 */ Fx velocity;
};

struct M { s32 m[9]; };

#pragma thumb on

struct F_ChaseCamera_Update;

extern "C" {
void NameHash_ctor_Camera(F_ChaseCamera_Update *, const char *);
void Fx_ctorRaw_Camera(F_ChaseCamera_Update *, s32);
void Fx_ctorValue_Camera(F_ChaseCamera_Update *, s32);
void Fx_ctorCopy_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update *);
}

struct F_ChaseCamera_Update {
    s32 v;
    F_ChaseCamera_Update() {}
    F_ChaseCamera_Update(const F_ChaseCamera_Update &o) { Fx_ctorCopy_Camera(this, &o); }
    F_ChaseCamera_Update(const char *s) { NameHash_ctor_Camera(this, s); }
    F_ChaseCamera_Update(int n) { Fx_ctorValue_Camera(this, n); }
    F_ChaseCamera_Update(s32 n, int) { Fx_ctorRaw_Camera(this, n); }
};
typedef struct { F_ChaseCamera_Update f[10]; } Ent_ChaseCamera_Update;

typedef struct {
    u8 pad0[4];
    void *obj;
    SpringVec body8;
    SpringVec body20;
    SpringFx s38;
    SpringFx s40;
    SpringFx s48;
    SpringFx s50;
    SpringFx s58;
    struct { s32 lo, hi; } range[8];
    s32 nRange;
    F_ChaseCamera_Update fa4;
    F_ChaseCamera_Update fa8;
    s32 cntac;
    u8 flagb0;
} Cam_ChaseCamera_Update;

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    F_ChaseCamera_Update v4() { F_ChaseCamera_Update r; ((void (*)(F_ChaseCamera_Update *, Obj *))(*(void ***)this)[4])(&r, this); return r; }
};

extern "C" {

extern char data_021040cc[];
extern s32 kChaseEntityEyeForward;
extern s32 data_02103ff4;
extern s32 kChaseEntityAtUp;
extern Ent_ChaseCamera_Update sChaseCameraParams[];
extern s32 kAiAiAllStarLeanFactor;
extern s32 kChaseLeanFactor;
extern s32 kAllStarPanDistance;
extern F_ChaseCamera_Update kFlipAngleMax;
extern F_ChaseCamera_Update kFlipAngleMin;
extern s32 kLookBehindAtForwardScale;
extern s32 kLookBehindAtUpScale;
extern s32 kChaseDistancePerSpeed;
extern F_ChaseCamera_Update kChaseDistanceFactorMax;
extern F_ChaseCamera_Update kAllStarPanMax;
extern u32 sDriftAngleGuard;
extern F_ChaseCamera_Update sDriftAngle;
extern s32 kDriftAngleDamping;
extern s32 kDriftAngleStiffness;
extern F_ChaseCamera_Update kDriftAngleZero;
extern F_ChaseCamera_Update kFlipAngleZero;

void *CameraManager_GetTarget(void *);
void *Entity_GetRotation(void *);
s32 NameHash_IsNotEqual_Camera(const F_ChaseCamera_Update &, const F_ChaseCamera_Update &);
VecFx32 *Entity_GetPosition(void *);
void Vec_Scale_Camera(VecFx32 *, const VecFx32 *, const s32 &);
void Vec_Add_Camera(VecFx32 *, const VecFx32 *, const VecFx32 *);
VecFx32 *Mtx33_GetForward_Camera(void *);
VecFx32 *Mtx33_GetUp_Camera(void *);
void Vec_Assign_Camera(VecFx32 *, const VecFx32 *);
s32 Racer_GetCharacter(void *);
s32 Racer_GetPathNode(void *);
M *Vehicle_GetBodyRotation(void *);
M *Racer_GetVisualRotation(void *);
void Mtx33_ctorCopy_Camera(M *, const M *);
void Vec_ctorCopy_Camera(VecFx32 *, const VecFx32 *);
void Vec_ctorAll_Camera(VecFx32 *, s32);
void SpringVec_ctor(SpringVec *, const VecFx32 *, const VecFx32 *);
void SpringVec_Assign(SpringVec *, const SpringVec *);
void Fx_SetRaw_Camera(F_ChaseCamera_Update *, s32);
void Fx_ctor_Camera(F_ChaseCamera_Update *);
s32 Racer_IsAllStarActive(void *);
s32 Racer_GetTotalTurnRate(void *);
void Fx_MulConst_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &, const s32 &);
void Racer_GetSpeed(F_ChaseCamera_Update *, void *);
void Fx_Mul_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &, const F_ChaseCamera_Update &);
void Fx_Assign_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &);
VecFx32 *Vec_AsConstVecFx32_Camera(VecFx32 *);
void Fx_Sin_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &);
s32 Fx_GetRaw_Camera(const F_ChaseCamera_Update &);
void Fx_Cos_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &);
void MTX_RotAxis33(M *, VecFx32 *, s32, s32);
VecFx32 *Vec_AsVecFx32_Camera(VecFx32 *);
void MTX_MultVec33(VecFx32 *, M *, VecFx32 *);
s32 Racer_IsLookingBehind(void *);
void SpringVec_Update(SpringVec *, VecFx32 *, const F_ChaseCamera_Update &, const F_ChaseCamera_Update &);
void SpringVec_GetValue(VecFx32 *, const SpringVec *);
s32 Racer_IsViewFlipped(void *);
s32 Fx_IsLess_Camera(F_ChaseCamera_Update *, F_ChaseCamera_Update *);
void Fx_AddAngle_Camera(F_ChaseCamera_Update *, s32);
s32 Fx_IsAngleGreater_Camera(F_ChaseCamera_Update *, F_ChaseCamera_Update *);
void Fx_SubAngle_Camera(F_ChaseCamera_Update *, s32);
void Fx_Negate_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &);
void Vec_AddAssign_Camera(VecFx32 *, const VecFx32 *);
void SpringFx_Set(SpringFx *, const F_ChaseCamera_Update &, const F_ChaseCamera_Update &);
s32 Racer_IsOnGround(void *);
void SpringFx_Update(SpringFx *, const F_ChaseCamera_Update &, const F_ChaseCamera_Update &, const F_ChaseCamera_Update &);
s32 Racer_IsSpunOut(void *);
s32 Fx_IsGreater_Camera(F_ChaseCamera_Update *, F_ChaseCamera_Update *);
void Fx_Sub_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &, const F_ChaseCamera_Update &);
void Fx_MulAssign_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &);
void Fx_AddAssign_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &);
void SpringFx_GetValue(F_ChaseCamera_Update *, const SpringFx &);
void Vec_ctor_Camera(VecFx32 *);
s32 Racer_UsesSurfaceGravity(void *);
s32 Racer_IsStartingAllStar(void *);
VecFx32 *Mtx33_GetRight_Camera(void *);
void Fx_AddRaw_Camera(F_ChaseCamera_Update *, s32);
s32 Racer_IsDriftingOrRecovering(void *);
VecFx32 *Racer_GetVelocity(void *);
s32 Vec_IsNonZero_Camera(VecFx32 *);
void Vec_GetNormalized_Camera(VecFx32 *, VecFx32 *);
s32 Vec_Dot_Camera(VecFx32 *, VecFx32 *);
u16 FX_AcosIdx(s32);
void Fx_MulAssignRaw_Camera(F_ChaseCamera_Update *, s32);
void Fx_SetValue_Camera(F_ChaseCamera_Update *, s32);
s32 Racer_IsReversing(void *);
void Vec_Negate_Camera(VecFx32 *, VecFx32 *);
s32 Fx_IsNotEqual_Camera(const F_ChaseCamera_Update &, const F_ChaseCamera_Update &);
void CameraManager_GetEye(VecFx32 *, void *);
void Vec_Sub_Camera(VecFx32 *, const VecFx32 *, const VecFx32 *);
VecFx32 *Vec_Normalize_Camera(VecFx32 *);
void SpringVec_Set(SpringVec *, VecFx32 *, VecFx32 *);
s32 FX_SinIdx_Camera(s32);
s32 FX_CosIdx_Camera(s32);
s32 Vec_GetLength_Camera(VecFx32 *);
s32 Racer_IsInAllStarTransition(void *);
s32 Racer_GetDriveState(void *);
s32 Racer_GetInitialBoostTimer(void *);
void Fx_Add_Camera(F_ChaseCamera_Update *, const F_ChaseCamera_Update &, const F_ChaseCamera_Update &);

}

/* The helpers write their result through the first argument. */
static inline F_ChaseCamera_Update Fx_MulConst_CameraRet(const F_ChaseCamera_Update &a, const s32 &b) { F_ChaseCamera_Update r; Fx_MulConst_Camera(&r, a, b); return r; }
static inline F_ChaseCamera_Update Racer_GetSpeedRet(void *a) { F_ChaseCamera_Update r; Racer_GetSpeed(&r, a); return r; }
static inline F_ChaseCamera_Update Fx_Mul_CameraRet(const F_ChaseCamera_Update &a, const F_ChaseCamera_Update &b) { F_ChaseCamera_Update r; Fx_Mul_Camera(&r, a, b); return r; }
static inline F_ChaseCamera_Update Fx_Sin_CameraRet(const F_ChaseCamera_Update &a) { F_ChaseCamera_Update r; Fx_Sin_Camera(&r, a); return r; }
static inline F_ChaseCamera_Update Fx_Cos_CameraRet(const F_ChaseCamera_Update &a) { F_ChaseCamera_Update r; Fx_Cos_Camera(&r, a); return r; }
static inline F_ChaseCamera_Update Fx_Negate_CameraRet(const F_ChaseCamera_Update &a) { F_ChaseCamera_Update r; Fx_Negate_Camera(&r, a); return r; }
static inline F_ChaseCamera_Update Fx_Sub_CameraRet(const F_ChaseCamera_Update &a, const F_ChaseCamera_Update &b) { F_ChaseCamera_Update r; Fx_Sub_Camera(&r, a, b); return r; }
static inline F_ChaseCamera_Update SpringFx_GetValueRet(const SpringFx &a) { F_ChaseCamera_Update r; SpringFx_GetValue(&r, a); return r; }
static inline F_ChaseCamera_Update Fx_Add_CameraRet(const F_ChaseCamera_Update &a, const F_ChaseCamera_Update &b) { F_ChaseCamera_Update r; Fx_Add_Camera(&r, a, b); return r; }

static inline void Offset2(VecFx32 *out, const VecFx32 *pos, M *m, const s32 &y, const s32 &z,
                           VecFx32 *L2c8, VecFx32 *L2bc, VecFx32 *L2b0, VecFx32 *L2a4)
{
    Vec_Scale_Camera(L2b0, Mtx33_GetForward_Camera(m), y);
    Vec_Add_Camera(L2bc, pos, L2b0);
    Vec_Scale_Camera(L2a4, Mtx33_GetUp_Camera(m), z);
    Vec_Add_Camera(L2c8, L2bc, L2a4);
    Vec_Assign_Camera(out, L2c8);
}
static inline void Offset3(VecFx32 *out, const VecFx32 *pos, M *m, const s32 &y, const s32 &z, const s32 &x,
                           VecFx32 *L280, VecFx32 *L274, VecFx32 *L268, VecFx32 *L25c, VecFx32 *L250, VecFx32 *L244, VecFx32 *L238)
{
    Vec_Scale_Camera(L25c, Mtx33_GetForward_Camera(m), y);
    Vec_Add_Camera(L268, pos, L25c);
    Vec_Scale_Camera(L250, Mtx33_GetUp_Camera(m), z);
    Vec_Add_Camera(L274, L268, L250);
    Vec_Scale_Camera(L238, Mtx33_GetRight_Camera(m), kAllStarPanDistance);
    Vec_Scale_Camera(L244, L238, x);
    Vec_Add_Camera(L280, L274, L244);
    Vec_Assign_Camera(out, L280);
}

extern "C" void ChaseCamera_Update(Cam_ChaseCamera_Update *cam, VecFx32 *a1, VecFx32 *a2, VecFx32 *a3, F_ChaseCamera_Update *a4)
{
    M L478;
    VecFx32 L46c;
    VecFx32 L460;
    M L43c;
    VecFx32 L430;
    VecFx32 L424;
    VecFx32 L418;
    VecFx32 L40c;
    M L3e8;
    VecFx32 L3dc;
    M L3b8;
    VecFx32 L3ac, L3a0, L394, L388, L37c, L370;
    SpringVec L358;
    VecFx32 L34c, L340, L334, L328, L31c, L310, L304, L2f8, L2ec, L2e0, L2d4;
    VecFx32 L2c8, L2bc, L2b0, L2a4, L298, L28c, L280, L274, L268, L25c, L250, L244, L238;
    VecFx32 L22c, L220, L214, L208, L1fc, L1f0, L1e4, L1d8, L1cc, L1c0, L1b4, L1a8;
    VecFx32 L19c, L190, L184, L178;
    F_ChaseCamera_Update L174, L170, L16c, L168, L164, L160;
    void *p4;
    void *pm;
    Ent_ChaseCamera_Update *e;
    BOOL found;
    BOOL flag;
    int i;
    VecFx32 *pos;
    VecFx32 *ax;
    s32 s, c;

    p4 = CameraManager_GetTarget(cam->obj);
    pm = Entity_GetRotation(p4);
    if (NameHash_IsNotEqual_Camera(((Obj *)p4)->v4(), F_ChaseCamera_Update(data_021040cc))) {
        pos = Entity_GetPosition(p4);
        Vec_Scale_Camera(&L394, Mtx33_GetForward_Camera(pm), kChaseEntityEyeForward);
        Vec_Add_Camera(&L3a0, pos, &L394);
        Vec_Scale_Camera(&L388, Mtx33_GetUp_Camera(pm), data_02103ff4);
        Vec_Add_Camera(&L3ac, &L3a0, &L388);
        Vec_Assign_Camera(a1, &L3ac);
        Vec_Assign_Camera(a3, Mtx33_GetUp_Camera(pm));
        pos = Entity_GetPosition(p4);
        Vec_Scale_Camera(&L370, Mtx33_GetUp_Camera(pm), kChaseEntityAtUp);
        Vec_Add_Camera(&L37c, pos, &L370);
        Vec_Assign_Camera(a2, &L37c);
        return;
    }

    e = &sChaseCameraParams[Racer_GetCharacter(p4)];
    found = FALSE;
    for (i = 0; i < cam->nRange; i++) {
        if (Racer_GetPathNode(p4) >= cam->range[i].lo && Racer_GetPathNode(p4) <= cam->range[i].hi) {
            found = TRUE;
            break;
        }
    }
    { M *m = &L478; Mtx33_ctorCopy_Camera(m, found ? Vehicle_GetBodyRotation(p4) : Racer_GetVisualRotation(p4)); }
    Vec_ctorCopy_Camera(&L46c, Entity_GetPosition(p4));

    if (cam->flagb0) {
        Vec_ctorAll_Camera(&L340, 0);
        Vec_ctorCopy_Camera(&L34c, Mtx33_GetUp_Camera(&L478));
        SpringVec_ctor(&L358, &L34c, &L340);
        SpringVec_Assign(&cam->body8, &L358);
        Fx_SetRaw_Camera(&cam->fa8, -0x1000);
    } else {
        Vec_ctorCopy_Camera(&L460, Mtx33_GetUp_Camera(&L478));
        Fx_ctor_Camera(&L174);
        if (Racer_GetCharacter(p4) == 0xe && Racer_IsAllStarActive(p4)) {
            Fx_Assign_Camera(&L174, Fx_MulConst_CameraRet(F_ChaseCamera_Update(Racer_GetTotalTurnRate(p4), 0), kAiAiAllStarLeanFactor));
        } else {
            Fx_Assign_Camera(&L174, Fx_Mul_CameraRet(Fx_MulConst_CameraRet(F_ChaseCamera_Update(Racer_GetTotalTurnRate(p4), 0), kChaseLeanFactor), Racer_GetSpeedRet(p4)));
        }
        ax = Vec_AsConstVecFx32_Camera(Mtx33_GetForward_Camera(&L478));
        s = Fx_GetRaw_Camera(Fx_Sin_CameraRet(L174));
        c = Fx_GetRaw_Camera(Fx_Cos_CameraRet(L174));
        MTX_RotAxis33(&L43c, ax, s, c);
        MTX_MultVec33(Vec_AsConstVecFx32_Camera(&L460), &L43c, Vec_AsVecFx32_Camera(&L460));
        SpringVec_Update(&cam->body8, &L460, F_ChaseCamera_Update(-Racer_IsLookingBehind(p4) ? 0x23d : 0xa4, 0), F_ChaseCamera_Update(0x533, 0));
    }

    SpringVec_GetValue(&L334, &cam->body8);
    Vec_Assign_Camera(a3, &L334);
    if (Racer_IsViewFlipped(p4)) {
        if (Fx_IsLess_Camera(&cam->fa4, &kFlipAngleMax))
            Fx_AddAngle_Camera(&cam->fa4, 0x400);
    } else {
        if (Fx_IsAngleGreater_Camera(&cam->fa4, &kFlipAngleMin))
            Fx_SubAngle_Camera(&cam->fa4, 0x400);
    }

    if (Racer_IsLookingBehind(p4)) {
        Vec_Scale_Camera(&L310, Mtx33_GetForward_Camera(pm), Fx_GetRaw_Camera(Fx_Negate_CameraRet(e->f[5])));
        Vec_Scale_Camera(&L31c, &L310, kLookBehindAtForwardScale);
        Vec_Add_Camera(&L328, &L46c, &L31c);
        Vec_Assign_Camera(a2, &L328);
        Vec_Scale_Camera(&L2f8, Mtx33_GetUp_Camera(pm), Fx_GetRaw_Camera(e->f[4]));
        Vec_Scale_Camera(&L304, &L2f8, kLookBehindAtUpScale);
        Vec_AddAssign_Camera(a2, &L304);
    } else {
        Vec_Scale_Camera(&L2e0, Mtx33_GetForward_Camera(pm), Fx_GetRaw_Camera(e->f[5]));
        Vec_Add_Camera(&L2ec, &L46c, &L2e0);
        Vec_Assign_Camera(a2, &L2ec);
        Vec_Scale_Camera(&L2d4, Mtx33_GetUp_Camera(pm), Fx_GetRaw_Camera(e->f[4]));
        Vec_AddAssign_Camera(a2, &L2d4);
    }

    Fx_ctor_Camera(&L170);
    Fx_ctor_Camera(&L16c);
    Fx_ctor_Camera(&L168);
    if (cam->flagb0) {
        SpringFx_Set(&cam->s40, F_ChaseCamera_Update(e->f[0]), F_ChaseCamera_Update(0));
        SpringFx_Set(&cam->s48, F_ChaseCamera_Update(e->f[6]), F_ChaseCamera_Update(0));
        SpringFx_Set(&cam->s58, F_ChaseCamera_Update(0), F_ChaseCamera_Update(0));
        SpringFx_Set(&cam->s50, F_ChaseCamera_Update(0), F_ChaseCamera_Update(0));
    } else {
        SpringFx_Update(&cam->s40, Racer_IsOnGround(p4) ? e->f[0] : e->f[1], F_ChaseCamera_Update(0x266, 0), F_ChaseCamera_Update(0x59a, 0));
        Fx_ctor_Camera(&L164);
        if (Racer_IsSpunOut(p4)) {
            Fx_Assign_Camera(&L164, e->f[8]);
        } else if (!Racer_IsOnGround(p4)) {
            Fx_Assign_Camera(&L164, e->f[7]);
        } else {
            Fx_Assign_Camera(&L164, Fx_MulConst_CameraRet(Racer_GetSpeedRet(p4), kChaseDistancePerSpeed));
            if (Fx_IsGreater_Camera(&L164, &kChaseDistanceFactorMax))
                Fx_SetRaw_Camera(&L164, 0x1000);
            Fx_MulAssign_Camera(&L164, Fx_Sub_CameraRet(e->f[7], e->f[6]));
            Fx_AddAssign_Camera(&L164, F_ChaseCamera_Update(e->f[6]));
        }
        SpringFx_Update(&cam->s48, L164, F_ChaseCamera_Update(0x400, 0), F_ChaseCamera_Update(0x800, 0));
    }
    Fx_Assign_Camera(&L170, SpringFx_GetValueRet(cam->s40));
    Fx_Assign_Camera(&L16c, SpringFx_GetValueRet(cam->s48));
    Vec_ctor_Camera(&L430);

    flag = FALSE;
    if (Racer_IsLookingBehind(p4)) {
        SpringFx_Set(&cam->s50, F_ChaseCamera_Update(0), F_ChaseCamera_Update(0));
        Offset2(&L430, &L46c, &L478, Fx_GetRaw_Camera(L16c), Fx_GetRaw_Camera(L170),
                &L2c8, &L2bc, &L2b0, &L2a4);
        flag = Racer_UsesSurfaceGravity(p4);
    } else if (Racer_IsStartingAllStar(p4)) {
        Vec_Assign_Camera(a2, &L46c);
        Vec_Scale_Camera(&L298, (SpringVec_GetValue(&L28c, &cam->body8), &L28c), Fx_GetRaw_Camera(e->f[3]));
        Vec_AddAssign_Camera(a2, &L298);
        Offset3(&L430, &L46c, &L478, Fx_GetRaw_Camera(e->f[9]), Fx_GetRaw_Camera(e->f[2]), Fx_GetRaw_Camera(cam->fa8),
                &L280, &L274, &L268, &L25c, &L250, &L244, &L238);
        Fx_AddRaw_Camera(&cam->fa8, 0x66);
        if (Fx_IsGreater_Camera(&cam->fa8, &kAllStarPanMax))
            Fx_SetRaw_Camera(&cam->fa8, 0x1000);
        SpringFx_Set(&cam->s50, F_ChaseCamera_Update(0), F_ChaseCamera_Update(0));
    } else {
        if (!(sDriftAngleGuard & 1)) {
            Fx_ctor_Camera(&sDriftAngle);
            sDriftAngleGuard |= 1;
        }
        if (Racer_IsDriftingOrRecovering(p4) && Vec_IsNonZero_Camera(Racer_GetVelocity(p4))) {
            Vec_ctorCopy_Camera(&L424, Mtx33_GetRight_Camera(&L478));
            Vec_GetNormalized_Camera(&L22c, Racer_GetVelocity(p4));
            Fx_SetRaw_Camera(&sDriftAngle,
                (s32)(((u64)FX_AcosIdx(Vec_Dot_Camera(&L424, &L22c)) * 0x6487fULL + 0x80000ULL) >> 20) - 0x1922);
            Fx_MulAssignRaw_Camera(&sDriftAngle, -0x1400);
            flag = FALSE;
        } else {
            Fx_SetValue_Camera(&sDriftAngle, 0);
            if (Racer_IsReversing(p4)) {
                if (Fx_GetRaw_Camera(Racer_GetSpeedRet(p4)) != 0) {
                    flag = TRUE;
                    goto join;
                }
            }
            flag = FALSE;
        }
    join:
        SpringFx_Update(&cam->s50, sDriftAngle, F_ChaseCamera_Update(kDriftAngleStiffness, 0), F_ChaseCamera_Update(kDriftAngleDamping, 0));
        Vec_Scale_Camera(&L418, (Vec_Negate_Camera(&L220, Mtx33_GetForward_Camera(&L478)), &L220), Fx_GetRaw_Camera(L16c));
        if (Fx_IsNotEqual_Camera(SpringFx_GetValueRet(cam->s50), kDriftAngleZero)) {
            Vec_ctorCopy_Camera(&L40c, Mtx33_GetUp_Camera(&L478));
            ax = Vec_AsConstVecFx32_Camera(&L40c);
            s = Fx_GetRaw_Camera(Fx_Sin_CameraRet(SpringFx_GetValueRet(cam->s50)));
            c = Fx_GetRaw_Camera(Fx_Cos_CameraRet(SpringFx_GetValueRet(cam->s50)));
            MTX_RotAxis33(&L3e8, ax, s, c);
            MTX_MultVec33(Vec_AsConstVecFx32_Camera(&L418), &L3e8, Vec_AsVecFx32_Camera(&L418));
        }
        Vec_Scale_Camera(&L214, Mtx33_GetUp_Camera(&L478), Fx_GetRaw_Camera(L170));
        Vec_AddAssign_Camera(&L418, &L214);
        Vec_Add_Camera(&L208, &L46c, &L418);
        Vec_Assign_Camera(&L430, &L208);
    }

    Fx_ctor_Camera(&L160);
    F_ChaseCamera_Update L15c(0);
    CameraManager_GetEye(&L1f0, cam->obj);
    Vec_Add_Camera(&L1e4, &L46c, Mtx33_GetUp_Camera(&L478));
    Vec_Sub_Camera(&L1fc, &L1f0, &L1e4);
    if (Vec_Dot_Camera(&L1fc, Mtx33_GetUp_Camera(&L478)) < 0 || found) {
        Fx_SetRaw_Camera(&L160, 0x600);
        cam->cntac = 10;
    } else if (cam->cntac != 0) {
        Fx_SetRaw_Camera(&L160, 0x600);
        cam->cntac = cam->cntac - 1;
    } else {
        if (Racer_IsLookingBehind(p4))
            Fx_SetRaw_Camera(&L160, 0xe00);
        else
            Fx_SetRaw_Camera(&L160, 0x466);
    }

    if (flag || cam->cntac != 0) {
        SpringFx_Update(&cam->s58, F_ChaseCamera_Update(0x23000, 0), F_ChaseCamera_Update(0x100, 0), F_ChaseCamera_Update(0x800, 0));
    } else {
        SpringFx_Update(&cam->s58, F_ChaseCamera_Update(0, 0), F_ChaseCamera_Update(0x100, 0), F_ChaseCamera_Update(0x800, 0));
    }
    Fx_Assign_Camera(&L168, SpringFx_GetValueRet(cam->s58));
    Vec_Scale_Camera(&L1d8, Mtx33_GetUp_Camera(&L478), Fx_GetRaw_Camera(Fx_Add_CameraRet(L168, L15c)));
    Vec_AddAssign_Camera(&L430, &L1d8);
    Vec_Sub_Camera(&L1cc, &L430, a2);
    Vec_ctorCopy_Camera(&L3dc, Vec_Normalize_Camera(&L1cc));
    if (cam->flagb0) {
        Vec_ctorAll_Camera(&L1b4, 0);
        Vec_ctorCopy_Camera(&L1c0, &L3dc);
        SpringVec_Set(&cam->body20, &L1c0, &L1b4);
    } else {
        SpringVec_Update(&cam->body20, &L3dc, F_ChaseCamera_Update(L160), F_ChaseCamera_Update(0x400, 0));
    }
    if (Fx_IsAngleGreater_Camera(&cam->fa4, &kFlipAngleZero)) {
        SpringVec_GetValue(&L1a8, &cam->body20);
        ax = Vec_AsConstVecFx32_Camera(&L1a8);
        s = FX_SinIdx_Camera(Fx_GetRaw_Camera(cam->fa4));
        c = FX_CosIdx_Camera(Fx_GetRaw_Camera(cam->fa4));
        MTX_RotAxis33(&L3b8, ax, s, c);
        MTX_MultVec33(Vec_AsConstVecFx32_Camera(a3), &L3b8, Vec_AsVecFx32_Camera(a3));
    }
    Vec_Sub_Camera(&L178, &L430, &L46c);
    Vec_Scale_Camera(&L190, (SpringVec_GetValue(&L184, &cam->body20), &L184), Vec_GetLength_Camera(&L178));
    Vec_Add_Camera(&L19c, &L46c, &L190);
    Vec_Assign_Camera(a1, &L19c);

    F_ChaseCamera_Update L158(0x1c000, 0);
    F_ChaseCamera_Update L154(0xa000, 0);
    F_ChaseCamera_Update L150(0x37000, 0);
    F_ChaseCamera_Update L14c(0x14000, 0);
    F_ChaseCamera_Update L148(0x22000, 0);
    F_ChaseCamera_Update L144(0x10a, 0);
    F_ChaseCamera_Update L140(0x666, 0);
    if (cam->flagb0) {
        SpringFx_Set(&cam->s38, F_ChaseCamera_Update(L158), F_ChaseCamera_Update(0));
    } else {
        F_ChaseCamera_Update L13c;
        Fx_ctor_Camera(&L13c);
        if (Racer_IsInAllStarTransition(p4)) {
            Fx_Assign_Camera(&L13c, L14c);
        } else if (Racer_IsAllStarActive(p4)) {
            if (Racer_GetDriveState(p4) == 1) {
                if (Racer_GetInitialBoostTimer(p4) < 0x14)
                    Fx_Assign_Camera(&L13c, L150);
                else
                    Fx_Assign_Camera(&L13c, L154);
            } else {
                Fx_Assign_Camera(&L13c, L158);
            }
        } else if (Racer_GetDriveState(p4) == 1) {
            if (Racer_GetInitialBoostTimer(p4) < 0x14)
                Fx_Assign_Camera(&L13c, L150);
            else
                Fx_Assign_Camera(&L13c, L154);
        } else if (Racer_GetDriveState(p4) == 2) {
            Fx_Assign_Camera(&L13c, L148);
        } else {
            Fx_Assign_Camera(&L13c, L158);
        }
        SpringFx_Update(&cam->s38, L13c, F_ChaseCamera_Update(L144), F_ChaseCamera_Update(L140));
    }
    Fx_Assign_Camera(a4, SpringFx_GetValueRet(cam->s38));
    cam->flagb0 = 0;
}

#pragma thumb reset
