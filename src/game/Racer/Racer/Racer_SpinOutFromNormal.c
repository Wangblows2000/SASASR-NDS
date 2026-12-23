// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

struct Vec_02028634 {
    fx32 x, y, z;
    Vec_02028634() {}
    Vec_02028634(const Vec_02028634 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02028634 &operator=(const Vec_02028634 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

typedef struct {
    u8 pad0[8];
    fx32 f8;
} UnkCfg_02028634;

typedef struct {
    u8 pad0[0x24];
    void *f24;
} UnkCam_02028634;

typedef struct {
    u8 pad0[0x48];
    UnkCam_02028634 *f48;
    u8 pad4c[0x77c - 0x4c];
    s32 f77c;
} UnkMgr_02028634;

typedef struct {
    u8 pad0[4];
    Vec_02028634 pos;   /* 0x004 */
    Vec_02028634 f10;   /* 0x010 */
    u8 pad1c[0x764 - 0x1c];
    void *f764;
    u8 pad768[0x814 - 0x768];
    s32 f814;
    u8 pad818[0x85a - 0x818];
    u8 f85a;
    u8 pad85b[0x86c - 0x85b];
    s32 f86c;
    u8 pad870[0x8c0 - 0x870];
    u8 f8c0;
    u8 pad8c1[0x908 - 0x8c1];
    s32 f908;
    u8 pad90c[0x928 - 0x90c];
    s32 f928;
    u8 pad92c[0x930 - 0x92c];
    s32 f930;
    u8 pad934[0xa60 - 0x934];
    Vec_02028634 fa60;
} UnkRacer_02028634;

extern "C" {
extern UnkCfg_02028634 data_02105dd0;
extern void *gAudioManager;
extern UnkMgr_02028634 *gRace;

fx32 VEC_DotProduct(const Vec_02028634 *a, const Vec_02028634 *b);
fx32 FX_Mul(fx32 a, fx32 b);
void VEC_Normalize(const Vec_02028634 *a, Vec_02028634 *b);
void RacerAnimator_PlaySpinLeft(void *p);
void RacerAnimator_PlaySpinRight(void *p);
void AudioManager_PlayEffect3D(void *a, u32 b, Vec_02028634 *v);
void Racer_SetDriveState(UnkRacer_02028634 *p, s32 a);
void Rumble_PlayLightHit(void);
void Racer_SpinOutFromNormal(UnkRacer_02028634 *p, const Vec_02028634 *n, const fx32 *pscale);
}

static inline fx32 FxMul_02028634(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_02028634(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline Vec_02028634 Scale_02028634(const Vec_02028634 &a, fx32 k)
{
    Vec_02028634 r;
    Set_02028634((s32 *)&r, FxMul_02028634(a.x, k), FxMul_02028634(a.y, k), FxMul_02028634(a.z, k));
    return r;
}

static inline void SubEq_02028634(Vec_02028634 &a, const Vec_02028634 &b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}

#pragma thumb on
void Racer_SpinOutFromNormal(UnkRacer_02028634 *p, const Vec_02028634 *n, const fx32 *pscale)
{
    fx32 d;
    fx32 scale;
    fx32 inv;
    Vec_02028634 pos;
    BOOL f;

    if (p->f908 != 0) {
        return;
    }
    d = VEC_DotProduct(&p->f10, n);
    p->f85a = 0;
    p->f8c0 = 0;
    if (d >= data_02105dd0.f8) {
        RacerAnimator_PlaySpinLeft(p->f764);
    } else {
        RacerAnimator_PlaySpinRight(p->f764);
    }
    pos.x = p->pos.x;
    pos.y = p->pos.y;
    pos.z = p->pos.z;
    AudioManager_PlayEffect3D(gAudioManager, 0xb7a447eb, &pos);
    scale = *pscale;
    inv = FX_Mul(0x2000, VEC_DotProduct(n, &p->fa60));
    SubEq_02028634(p->fa60, Scale_02028634(*n, inv));
    if (p->fa60.x != 0 || p->fa60.y != 0 || p->fa60.z != 0) {
        VEC_Normalize(&p->fa60, &p->fa60);
    }
    {
        fx32 k = *(const fx32 *)&scale;   /* a second copy, not propagated */
        p->fa60.x = FxMul_02028634(p->fa60.x, k);
        p->fa60.y = FxMul_02028634(p->fa60.y, k);
        p->fa60.z = FxMul_02028634(p->fa60.z, k);
    }
    p->f908 = 30;
    f = (p->f814 == 2 || p->f814 == 1) ? TRUE : FALSE;
    if (f) {
        Racer_SetDriveState(p, 0);
    }
    p->f86c = 0;
    if (gRace->f48->f24 == p) {
        Rumble_PlayLightHit();
    }
    if (p->f930 == 0) {
        if (gRace->f77c == 2) {
            p->f928 += 1000;
            if (p->f928 > 10000) {
                p->f928 = 10000;
            }
            if (p->f928 < 0) {
                p->f928 = 0;
            }
        }
        p->f930 = 60;
    }
}
#pragma thumb reset
