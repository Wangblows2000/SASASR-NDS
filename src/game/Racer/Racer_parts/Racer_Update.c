// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Racer/Racer.h"
#include "engine/Audio/STAudio.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Math/Math.h"
#include "engine/Math/Vector.h"
#include "engine/Model/Model.h"
#include "engine/Movie/Movie.h"
#include "game/Audio/AudioManager.h"
#include "game/Entities/Entity.h"
#include "game/Entities/Trap.h"
#include "game/HUD/Hud.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Network/NetController.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/RacerAnimator.h"
#include "game/Save/GameData.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_sincos.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

typedef struct CpN_01ff90ec CpN_01ff90ec;
typedef struct CpTab_01ff90ec CpTab_01ff90ec;
typedef struct Cp_01ff90ec Cp_01ff90ec;
typedef struct G64_01ff90ec G64_01ff90ec;
typedef struct G70_01ff90ec G70_01ff90ec;
typedef struct MtxP_01ff90ec MtxP_01ff90ec;
typedef struct NodeA_01ff90ec NodeA_01ff90ec;
typedef struct NodeB_01ff90ec NodeB_01ff90ec;
typedef struct Node_01ff90ec Node_01ff90ec;
typedef struct Prm_01ff90ec Prm_01ff90ec;
typedef struct Rand_01ff90ec Rand_01ff90ec;
typedef struct Snd_01ff90ec Snd_01ff90ec;
typedef struct Sub764_01ff90ec Sub764_01ff90ec;

struct MtxP_01ff90ec { s32 m[9]; };

struct NodeA_01ff90ec { u8 pad0[0xb0]; u8 bb0; };

struct NodeB_01ff90ec { u8 pad0[0xc]; s32 fc; u8 pad10[4]; s32 f14; };

struct Node_01ff90ec { u8 pad0[4]; u8 b4; u8 pad5[0xb]; NodeA_01ff90ec *f10; NodeB_01ff90ec *f14; s32 f18; u8 pad1c[0x12]; u8 b2e; };

struct Sub764_01ff90ec { u8 pad0[0x114]; s32 f114; };

struct Cp_01ff90ec { u8 pad0[0x1a]; u16 b0 : 5; u16 b5 : 4; u16 b9 : 7; s32 f1c; };

struct CpN_01ff90ec { u8 pad0[4]; s32 n; };

struct CpTab_01ff90ec { Cp_01ff90ec *cps; s32 f4; CpN_01ff90ec *f8; };

struct G70_01ff90ec { u8 pad0[0x2658]; CpTab_01ff90ec *tab; };

struct G64_01ff90ec { u8 pad0[0x174]; u8 save[4]; u8 pad178[0xbd5 - 0x178]; u8 bbd5; };

struct Snd_01ff90ec { u8 pad0[0x12]; u8 b12; };

struct Rand_01ff90ec { u64 x, mul, add; };

struct Prm_01ff90ec {
    u8 pad0[0x70 - 0x0];
    s32 p70;
    u8 pad74[0xdc - 0x74];
    s32 pdc;
    u8 pade0[0x108 - 0xe0];
    s32 p108;
    s32 p10c;
    s32 p110;
    s32 p114;
    s32 p118;
    s32 p11c;
    s32 p120;
    s32 p124;
    s32 p128;
    s32 p12c;
    s32 p130;
    s32 p134;
    s32 p138;
    s32 p13c;
    s32 p140;
    s32 p144;
    s32 p148;
    s32 p14c;
    s32 p150;
    s32 p154;
    s32 p158;
    s32 p15c;
    s32 p160;
    s32 p164;
    s32 p168;
    s32 p16c;
    s32 p170;
    s32 p174;
    s32 p178;
    s32 p17c;
    s32 p180;
    u8 pad184[0x19c - 0x184];
    s32 p19c;
    u8 pad1a0[0x1b0 - 0x1a0];
    s32 p1b0;
};

static inline fx32 FxMul_01ff90ec(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_01ff90ec {
    fx32 x, y, z;
    Vec_01ff90ec() {}
    Vec_01ff90ec(fx32 a, fx32 b, fx32 c) { ((fx32 *)this)[0] = a; ((fx32 *)this)[1] = b; ((fx32 *)this)[2] = c; }
    Vec_01ff90ec(const Vec_01ff90ec &o) { ((fx32 *)this)[0] = o.x; ((fx32 *)this)[1] = o.y; ((fx32 *)this)[2] = o.z; }
    Vec_01ff90ec &operator=(const Vec_01ff90ec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Mtx_01ff90ec_Racer_Update { Vec_01ff90ec r[3]; };
struct Body_01ff90ec_Racer_Update { Vec_01ff90ec pos; };

struct VObj_01ff90ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
};
struct Model_01ff90ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void va(); virtual void vb();
    virtual void SetTint(s32 on);
    u8 pad4[0x34 - 4];
    Vec_01ff90ec scale;
    u8 pad40[9];
    u8 b49;
    void SetScale(const Vec_01ff90ec &v) { scale = v; }
};
struct Mode_01ff90ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void va(); virtual void vb();
    virtual void OnEnd(Racer_01ff90ec_Racer_Update *o);
};
struct Engine_01ff90ec {
    virtual void v0(); virtual void v1();
    virtual void Enable(s32 on);
};
struct Shadow_01ff90ec { u8 pad0[4]; u8 b4; u8 pad5[0xb]; Vec_01ff90ec pos; u8 pad1c[0xc]; MtxP_01ff90ec mtx; void SetPos(const Vec_01ff90ec &v) { pos = v; } };
struct Follow_01ff90ec_Racer_Update { u8 pad0[4]; Vec_01ff90ec pos; MtxP_01ff90ec mtx; };
struct Slot_01ff90ec_Racer_Update { s32 cp; s32 lap; Vec_01ff90ec pos; };
struct Cam_01ff90ec_Racer_Update { u8 pad0[0x20]; s32 f20; Racer_01ff90ec_Racer_Update *f24; Vec_01ff90ec f28; };
struct G6c_01ff90ec_Racer_Update { u8 pad0[0x48]; Cam_01ff90ec_Racer_Update *f48; s32 f4c; u8 pad50[0x10]; Mode_01ff90ec *f60; u8 pad64[0x77c - 0x64]; s32 f77c; };

struct Racer_01ff90ec_Racer_Update {
    u8 pad0[0x4 - 0x0];
    Vec_01ff90ec pos4;
    Mtx_01ff90ec_Racer_Update m10;
    Vec_01ff90ec scale;
    Node_01ff90ec* f40;
    u8 pad44[0x4c - 0x44];
    Shadow_01ff90ec* f4c;
    Body_01ff90ec_Racer_Update body;
    u8 pad5c[0xd8 - 0x5c];
    Mtx_01ff90ec_Racer_Update md8;
    Mtx_01ff90ec_Racer_Update mfc;
    u8 b120;
    u8 b121;
    u8 pad122[0x124 - 0x122];
    s32 f124;
    s32 f128;
    u8 pad12c[0x138 - 0x12c];
    u8 b138;
    u8 pad139[0x13c - 0x139];
    s32 f13c;
    u8 pad140[0x1cc - 0x140];
    u8 b1cc;
    u8 pad1cd[0x1d0 - 0x1cd];
    Vec_01ff90ec f1d0;
    s32 f1dc;
    u8 pad1e0[0x1ec - 0x1e0];
    s32 f1ec;
    s32 f1f0;
    u8 pad1f4[0x658 - 0x1f4];
    u8 b658;
    u8 pad659[0x65c - 0x659];
    s32 f65c;
    u8 b660;
    u8 b661;
    u8 pad662[0x664 - 0x662];
    s32 f664;
    u8 pad668[0x6a0 - 0x668];
    VObj_01ff90ec* f6a0;
    VObj_01ff90ec* f6a4;
    u8 pad6a8[0x72c - 0x6a8];
    s32 f72c;
    u8 pad730[0x764 - 0x730];
    Sub764_01ff90ec* f764;
    u8 pad768[0x76c - 0x768];
    Follow_01ff90ec_Racer_Update* f76c;
    Model_01ff90ec* f770;
    u8 pad774[0x7b4 - 0x774];
    u8 f7b4;
    u8 pad7b5[0x814 - 0x7b5];
    s32 f814;
    s32 f818;
    s32 f81c;
    s32 f820;
    s32 f824;
    s32 f828;
    s32 f82c;
    s32 f830;
    s32 f834;
    s32 f838;
    s32 f83c;
    s32 f840;
    u8 b844;
    u8 pad845[0x848 - 0x845];
    u8 b848;
    u8 pad849[0x84c - 0x849];
    s32 f84c;
    u8 pad850[0x854 - 0x850];
    s32 f854;
    u8 b858;
    u8 pad859[0x85a - 0x859];
    u8 b85a;
    u8 pad85b[0x87e - 0x85b];
    u8 b87e;
    u8 pad87f[0x8a8 - 0x87f];
    u8 b8a8;
    u8 pad8a9[0x8c4 - 0x8a9];
    s32 f8c4;
    s32 f8c8;
    s32 f8cc;
    s32 f8d0;
    u8 pad8d4[0x900 - 0x8d4];
    s32 f900;
    u8 pad904[0x908 - 0x904];
    s32 f908;
    u8 pad90c[0x910 - 0x90c];
    Vec_01ff90ec f910;
    s32 f91c;
    s32 f920;
    s32 f924;
    u8 pad928[0x92c - 0x928];
    u8 b92c;
    u8 pad92d[0x94c - 0x92d];
    s32 f94c;
    u8 pad950[0x958 - 0x950];
    s32 f958;
    u8 pad95c[0x960 - 0x95c];
    s32 f960;
    u8 pad964[0x975 - 0x964];
    u8 b975;
    u8 pad976[0x97c - 0x976];
    u8 b97c;
    u8 pad97d[0x980 - 0x97d];
    s32 f980;
    u8 b984;
    u8 b985;
    u8 pad986[0x988 - 0x986];
    s32 f988;
    u8 pad98c[0x9b4 - 0x98c];
    s32 f9b4;
    u8 pad9b8[0x9dc - 0x9b8];
    Mtx_01ff90ec_Racer_Update m9dc;
    Vec_01ff90ec fa00;
    Mtx_01ff90ec_Racer_Update ma0c;
    Mtx_01ff90ec_Racer_Update ma30;
    s32 fa54;
    s32 fa58;
    s32 fa5c;
    Vec_01ff90ec vel;
    Vec_01ff90ec acc;
    u8 ba78;
    u8 pada79[0xa7c - 0xa79];
    s32 fa7c;
    u8 pada80[0xaa8 - 0xa80];
    s32 faa8;
    u8 padaac[0xac0 - 0xaac];
    s32 fac0;
    s32 fac4;
    s32 fac8;
    u8 bacc;
    u8 padacd[0xad0 - 0xacd];
    s32 fad0;
    u8 padad4[0xae4 - 0xad4];
    Slot_01ff90ec_Racer_Update slots[5];
    s32 fb48;
    u8 padb4c[0xb50 - 0xb4c];
    s32 fb50;
    u8 padb54[0xb61 - 0xb54];
    u8 bb61;
    u8 bb62;
    u8 padb63[0xb64 - 0xb63];
    u32 fb64;
    u32 fb68;
    u8 padb6c[0xb70 - 0xb6c];
    u8 bb70;
    u8 padb71[0xb74 - 0xb71];
    s32 fb74;
    s32 fb78;
    u8 bb7c;
    u8 bb7d;
    u8 padb7e[0xb80 - 0xb7e];
    s32 fb80;
    s32 fb84;
    s32 fb88;
    u8 padb8c[0xb90 - 0xb8c];
    s32 fb90;
    s32 fb94;
    u8 padb98[0xba8 - 0xb98];
    Vec_01ff90ec fba8;
    Mtx_01ff90ec_Racer_Update fbb4;
    s32 fbd8;
    void* fbdc;
    void* fbe0;
    u8 padbe4[0xc50 - 0xbe4];
    u8 bc50;
    u8 padc51[0xc54 - 0xc51];
    s32 fc54;
};

extern "C" {

void Vehicle_UpdateGround(Racer_01ff90ec_Racer_Update *o, const Vec_01ff90ec &v, MtxP_01ff90ec *m, fx32 *g, fx32 *k, s32 a, s32 b, s32 c);
}

#define FX32_ONE_01ff90ec 0x1000
#define FX32_CONST_01ff90ec(x) ((fx32)(((x) > 0) ? ((x) * FX32_ONE_01ff90ec + 0.5f) : ((x) * FX32_ONE_01ff90ec - 0.5f)))
#define SINIDX_01ff90ec(i) FX_SinCosTable_[((i) >> 4) * 2]

static inline const Vec_01ff90ec *Row_01ff90ec(const Mtx_01ff90ec_Racer_Update *m, s32 i)
{
    return &m->r[i];
}

static inline const Vec_01ff90ec *Pos_01ff90ec(Racer_01ff90ec_Racer_Update *o)
{
    return &o->body.pos;
}

static inline const Vec_01ff90ec *GetF1d0_01ff90ec(Racer_01ff90ec_Racer_Update *o)
{
    return &o->f1d0;
}

static inline BOOL IsBoost_01ff90ec(Racer_01ff90ec_Racer_Update *o)
{
    BOOL r = TRUE;
    if (o->f814 != 2 && o->f814 != 1) {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsIdle_01ff90ec(Sub764_01ff90ec *p)
{
    BOOL r = TRUE;
    s32 v = p->f114;
    if (v != 0 && v != 3) {
        r = FALSE;
    }
    return r;
}

static inline void AddTurbo_01ff90ec(Racer_01ff90ec_Racer_Update *o, s32 n)
{
    if (sRacerShared.f14 != 0 && o->f814 != 2) {
        o->f91c += n;
        if (o->f91c > o->f72c) {
            o->f91c = o->f72c;
        }
    }
}

static inline void Boost_01ff90ec(Racer_01ff90ec_Racer_Update *o, s32 &v)
{
    s32 t;
    if (o->f854 < v) {
        o->f854 = v;
    }
    t = (v * (o->f72c / 4)) >> 12;
    if (o->f91c < t) {
        o->f91c = t;
    }
    ((void (*)(Racer_01ff90ec_Racer_Update *, s32))Racer_SetDriveState)(o, 1);
    AddTurbo_01ff90ec(o, 0x9c4);
    if (o->f834 == 0) {
        ((s32 (*)(u32, s32, s32))STAudio_Play)(0xcb11cc6a, 0, 0);
    }
}

static inline void Enable_01ff90ec(Engine_01ff90ec *e, s32 on)
{
    if (e != NULL) {
        e->Enable(on);
    }
}

static inline s32 Lap_01ff90ec(Racer_01ff90ec_Racer_Update *o)
{
    return o->fac4 != 1 ? o->fac0 - 1 : o->fac0;
}

static inline Vec_01ff90ec Add_01ff90ec(const Vec_01ff90ec &a, const Vec_01ff90ec &b)
{
    return Vec_01ff90ec(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vec_01ff90ec Sub_01ff90ec(const Vec_01ff90ec &a, const Vec_01ff90ec &b)
{
    return Vec_01ff90ec(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vec_01ff90ec Neg_01ff90ec(const Vec_01ff90ec &a)
{
    return Vec_01ff90ec(-a.x, -a.y, -a.z);
}

static inline Vec_01ff90ec Scale_01ff90ec(const Vec_01ff90ec &a, fx32 s)
{
    return Vec_01ff90ec(FxMul_01ff90ec(a.x, s), FxMul_01ff90ec(a.y, s), FxMul_01ff90ec(a.z, s));
}

static inline void Mul3_01ff90ec(Vec_01ff90ec &v, fx32 s)
{
    v.x = FxMul_01ff90ec(v.x, s);
    v.y = FxMul_01ff90ec(v.y, s);
    v.z = FxMul_01ff90ec(v.z, s);
}

static inline Vec_01ff90ec Scaled_01ff90ec(const Vec_01ff90ec &a, fx32 s)
{
    Vec_01ff90ec t = a;
    Mul3_01ff90ec(t, s);
    return t;
}

static inline fx32 LenSq_01ff90ec(const Vec_01ff90ec &v)
{
    return FxMul_01ff90ec(v.x, v.x) + FxMul_01ff90ec(v.y, v.y) + FxMul_01ff90ec(v.z, v.z);
}

static inline Vec_01ff90ec Norm_01ff90ec(Vec_01ff90ec t) { ((void (*)(const Vec_01ff90ec *, Vec_01ff90ec *))VEC_Normalize)(&t, &t); return t; }
static inline void Orthonormalize_01ff90ec(Mtx_01ff90ec_Racer_Update *m)
{
Vec_01ff90ec y = Norm_01ff90ec(*Row_01ff90ec(m,1)); Vec_01ff90ec z = Norm_01ff90ec(*Row_01ff90ec(m,2));
    ((void (*)(const Vec_01ff90ec *, const Vec_01ff90ec *, Vec_01ff90ec *))VEC_CrossProduct)(&y, &z, &m->r[0]);
    ((void (*)(const Vec_01ff90ec *, Vec_01ff90ec *))VEC_Normalize)(&m->r[0], &m->r[0]);
    ((void (*)(const Vec_01ff90ec *, const Vec_01ff90ec *, Vec_01ff90ec *))VEC_CrossProduct)(&m->r[0], &y, &m->r[2]);
    ((void (*)(const Vec_01ff90ec *, Vec_01ff90ec *))VEC_Normalize)(&m->r[2], &m->r[2]);
    m->r[1] = y;
}

static inline void RotAxis_01ff90ec(MtxP_01ff90ec *m, const Vec_01ff90ec &axis, fx32 a)
{
    s64 s = FX_SinFx64c(a);
    s64 c = FX_CosFx64c(a);
    MTX_RotAxis33((Mtx33_020cc738 *)m, (const VecFx32 *)&axis, (fx32)(s >> 20), (fx32)(c >> 20));
}

static inline u32 RandMax_01ff90ec(Rand_01ff90ec *r, u32 max)
{
    r->x = r->mul * r->x + r->add;
    return (u32)(((r->x >> 32) * (u64)max) >> 32);
}

static inline fx32 Abs_01ff90ec(fx32 a) { return a < 0 ? -a : a; }

struct MV_01ff90ec {
    fx32 x, y, z;
    MV_01ff90ec() {}
    MV_01ff90ec(const Vec_01ff90ec &v) { x = v.x; y = v.y; z = v.z; }
};

static inline Vec_01ff90ec Sub_01ff90ec(const Vec_01ff90ec &a, const MV_01ff90ec &b) { return Vec_01ff90ec(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline Vec_01ff90ec Sub_01ff90ec(const MV_01ff90ec &a, const Vec_01ff90ec &b) { return Vec_01ff90ec(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline fx32 Len_01ff90ec(const Vec_01ff90ec &v) { return ((fx32 (*)(const Vec_01ff90ec *))VEC_Mag)(&v); }
static inline void SubTo_01ff90ec(Vec_01ff90ec &a, const Vec_01ff90ec &b) { a.x -= b.x; a.y -= b.y; a.z -= b.z; }
static inline void Slip_01ff90ec(Racer_01ff90ec_Racer_Update *o, fx32 k)
{
    ((void (*)(Racer_01ff90ec_Racer_Update *, fx32 *))Racer_SpinOut)(o, &k);
}

static inline Vec_01ff90ec ShadowPos_01ff90ec(Racer_01ff90ec_Racer_Update *o)
{
    return Add_01ff90ec(*GetF1d0_01ff90ec(o), Scaled_01ff90ec(*Row_01ff90ec(&o->mfc, 1), 0x1800));
}

#pragma thumb on

void Racer_Update(Racer_01ff90ec_Racer_Update *o)
{
#ifdef PLATFORM_DC
    LocalPlayerScope scope(o);   /* pad, camera and fade of this racer's player */
#endif
    Vec_01ff90ec prev;
    Vec_01ff90ec push;
    Vec_01ff90ec n;
    MtxP_01ff90ec mtx;
    BOOL hit;

    if (o->b975) {
        o->f40->b4 = 0;
    }
    if (!(data_01ffff44 & 1)) {
        sRideHeight = 0x14000;
        data_01ffff44 |= 1;
    }
    if (!(data_01ffff3c & 1)) {
        sGroundMargin = 0x4000;
        data_01ffff3c |= 1;
    }
    prev = o->vel;
    if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f77c == 0) {
        u32 h = 0;
        ((void (*)(Racer_01ff90ec_Racer_Update *, u32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32))Racer_ApplyInputs)(o, &h, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    } else if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f77c == 1) {
        Enable_01ff90ec((Engine_01ff90ec *)o->f6a0, 0);
        if (o->b844) {
            o->f9b4 += 0x29;
            if (o->f9b4 > (*(Prm_01ff90ec *)&data_02105d50).p180) {
                o->f9b4 = 0x1000;
            }
        } else {
            o->f9b4 = FX_Mul(o->f9b4, 0xf33);
        }
        if (o->f9b4 >= (*(Prm_01ff90ec *)&data_02105d50).p17c && o->f9b4 < (*(Prm_01ff90ec *)&data_02105d50).p178) {
            o->b8a8 = 1;
        } else {
            o->b8a8 = 0;
        }
        {
            u32 h = 0;
            ((void (*)(Racer_01ff90ec_Racer_Update *, u32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32))Racer_ApplyInputs)(o, &h, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    } else if (!o->bacc) {
        if (o->f6a0 != NULL) {
            ((Engine_01ff90ec *)o->f6a0)->Enable(1);
            if (o->f814 == 1 || o->f814 == 2) {
                o->b844 = 1;
            }
        }
        if (o->b8a8) {
            o->b8a8 = 0;
            { fx32 k = 0xcd; Boost_01ff90ec(o, *(s32 *)&k); }
            if (o->f834 == 0) {
                ((void (*)(void *, s32))SaveData_UnlockChallenge)((*(G64_01ff90ec * *)&gGameData)->save, 0x1d);
            }
        }
    } else {
        Enable_01ff90ec((Engine_01ff90ec *)o->f6a0, 0);
        Enable_01ff90ec((Engine_01ff90ec *)o->f6a4, 1);
    }
    if (o->f908) {
        u32 h = 0;
        ((void (*)(Racer_01ff90ec_Racer_Update *, u32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32))Racer_ApplyInputs)(o, &h, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (--o->f908 < 0) {
            o->f908 = 0;
        }
    }
    if (o->f840 < (*(Prm_01ff90ec *)&data_02105d50).p174) o->f840 = -0x1000;
    if (o->f840 > (*(Prm_01ff90ec *)&data_02105d50).p170) o->f840 = 0x1000;
    if (o->f840 < (*(Prm_01ff90ec *)&data_02105d50).p16c) o->f840 = -0x1000;
    if (o->f840 > (*(Prm_01ff90ec *)&data_02105d50).p168) o->f840 = 0x1000;
    push.x = 0;
    push.y = 0;
    push.z = 0;
    MV_01ff90ec old;
    old = *Pos_01ff90ec(o);
    if (o->f814 == 1) {
        if (--o->f920 == 0) {
            if (o->b92c) {
                ((void (*)(Racer_01ff90ec_Racer_Update *, s32))Racer_SetDriveState)(o, 2);
            } else {
                ((void (*)(Racer_01ff90ec_Racer_Update *, s32))Racer_SetDriveState)(o, 0);
            }
        }
    }
    if (o->f814 == 2) {
        BOOL ok;
        if (o->f91c >= 0x37) {
            o->f91c -= 0x37;
            ok = TRUE;
        } else {
            o->f91c = 0;
            ok = FALSE;
        }
        if (!ok) {
            ((void (*)(Racer_01ff90ec_Racer_Update *, s32))Racer_SetDriveState)(o, 0);
        }
    }
    if (o->b87e && !o->b848 && !o->b120 && (o->f84c == 0 || RacerAnimator_IsTrickDone((UnkStruct_0202f828 *)o->f764)) && o->f124 > 6 &&
        o->f958 <= 0 && (!o->b1cc || o->f1dc > 0x28000)) {
        if (((BOOL (*)(Sub764_01ff90ec *))RacerAnimator_PlayTrick)(o->f764)) {
            o->f84c++;
        }
    }
    ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdatePickup)(o);
    if (!IsBoost_01ff90ec(o)) {
        o->f854 = 0;
    }
    if (o->f834 == 2) {
        n = o->fba8;
        mtx = *(MtxP_01ff90ec *)&o->fbb4;
        o->f8c4 = ((fx32 (*)(const Vec_01ff90ec *))VEC_Mag)(&n);
        n.y -= 0x333;
        o->vel = n;
        if (o->f8c4 < (*(Prm_01ff90ec *)&data_02105d50).p164) {
            o->f8c4 = 0;
        }
        o->ba78 = ((fx32 (*)(const Vec_01ff90ec *, const Vec_01ff90ec *))VEC_DotProduct)(&o->vel, Row_01ff90ec(&o->md8, 2)) < 0;
        o->f8cc = 0;
        o->f8d0 = 0;
        if (o->bb61 && (o->b120 == 1 || o->f124 < 0x1e)) {
            o->bb62 = 0;
        } else {
            o->bb62 = 1;
        }
    } else if (o->f814 == 4) {
        ((void (*)(Racer_01ff90ec_Racer_Update *, Vec_01ff90ec *, MtxP_01ff90ec *))Racer_UpdateFollowPath)(o, &n, &mtx);
    } else {
        ((void (*)(Racer_01ff90ec_Racer_Update *, Vec_01ff90ec *, MtxP_01ff90ec *))Racer_UpdateDriving)(o, &n, &mtx);
    }
#ifdef PLATFORM_DC
    if (LocalPlayer_Current() == 0)     /* the message of player 2 is in LocalHudState */
#endif
    if (o->f834 == 0 && (*(G64_01ff90ec * *)&gGameData)->bbd5) {
        Hud_SetWrongWay((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f4c, o->fac8 > 0x1e && !o->bacc);
    }
    hit = ((BOOL (*)(Racer_01ff90ec_Racer_Update *, Vec_01ff90ec *))Racer_CollideWithRacers)(o, &push);
    {
        fx32 g = sRideHeight;
        if (o->bb62) {
            g -= FX_Mul(o->vel.y, 0x5000) <= 0 ? FX_Mul(o->vel.y, 0x5000) : 0;
        }
        if (IsBoost_01ff90ec(o)) {
            g += 0x5000;
        }
        BOOL first;
        if (!o->b120 && o->f124 == 4 && o->fad0 == 2) {
            first = TRUE;
        } else {
            first = FALSE;
        }
        fx32 gg = g;
        fx32 kk = sGroundMargin;
        
        Vehicle_UpdateGround(o, Add_01ff90ec(n, push), &mtx, &gg, &kk, o->bb62 == 0, first, o->f834 == 2);
    }
    if (o->f834 == 0) {
        s32 now = 0;
        s32 was = 0;
        if (o->b120) {
            if (!o->bb70) {
                o->bb70 = 1;
                ((s32 (*)(u32, u16))STAudio_SetVolume)(0x3ee668be, 0);
            }
            s32 cur = o->f1ec;
            if (o->fb74 != cur) {
                was = o->fb74;
                now = cur;
                o->fb74 = cur;
            }
        } else if (o->bb70 == 1) {
            o->bb70 = 0;
            was = o->fb74;
            o->fb74 = 0;
            ((s32 (*)(u32, u16))STAudio_SetVolume)(0x3ee668be, 10000);
        }
        if (o->f838 == 2 || o->f838 == 3) {
            s32 vol;
            switch (was) {
            case 1:
                ((s32 (*)(u32))STAudio_Stop)(0xa706b025);
                break;
            case 2:
                ((s32 (*)(u32))STAudio_Stop)(0xa706b025);
                break;
            }
            vol = 0;
            if (o->f8c4 < (*(Prm_01ff90ec *)&data_02105d50).p160) {
                vol = ((0x14000 - o->f8c4) >> 12) * 100;
            }
            if (o->f8c4 < (*(Prm_01ff90ec *)&data_02105d50).p15c) {
                vol = 10000;
            }
            vol += o->f830;
            if (vol > 10000) {
                vol = 10000;
            }
            ((s32 (*)(u32, u16))STAudio_SetVolume)(0xa706b025, vol);
            fx32 p1 = FX_Mul(o->f8c4, (*(Prm_01ff90ec *)&data_02105d50).p158);
            ((s32 (*)(u32, fx32 *))STAudio_SetFreqOffset)(0xa706b025, &p1);
            ((s32 (*)(u32, u16))STAudio_SetVolume)(0xa706b025, vol);
            fx32 p2 = FX_Mul(o->f8c4, (*(Prm_01ff90ec *)&data_02105d50).p154);
            ((s32 (*)(u32, fx32 *))STAudio_SetFreqOffset)(0xa706b025, &p2);
            switch (now) {
            case 1:
                ((s32 (*)(u32, s32, s32))STAudio_Play)(0xa706b025, 0, 0);
                break;
            case 2:
                ((s32 (*)(u32, s32, s32))STAudio_Play)(0xa706b025, 0, 0);
                break;
            }
        }
    }
    if (o->fb90) {
        o->fb90++;
    }
    if (o->fb94) {
        o->fb94++;
    }
    if (o->b1cc) {
        BOOL near_ = o->b120 || o->f1dc < 0xc8000;
        if (near_) {
            Entity_SetTrackSection((u8 *)o, o->f1f0);
        }
#ifdef PLATFORM_DC
        if (LocalPlayer_Current() == 0)     /* view 2 is set by LocalSplit_Draw; one fog per frame */
#endif
        if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48->f24 == o && (*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48->f20 != 5) {
            if (near_) {
                ((void (*)(G70_01ff90ec *, s32))Track_SetVisibleSection)((*(G70_01ff90ec * *)&gTrack), o->f1f0);
            }
            if (o->fb50 != -1) {
                ((void (*)(G70_01ff90ec *, s32))Track_SelectFogArea)((*(G70_01ff90ec * *)&gTrack), o->fb50);
            }
        }
        if (o->f83c == 5 && !IsIdle_01ff90ec(o->f764)) {
            o->f4c->b4 = 0;
        } else {
            o->f4c->SetPos(ShadowPos_01ff90ec(o));
            o->f4c->mtx = *(MtxP_01ff90ec *)&o->mfc;
            if (!o->b975) {
                o->f4c->b4 = 1;
            } else {
                o->f4c->b4 = 0;
            }
        }
        if (o->b120 && o->fad0 == 0 && o->f65c > 0x78 && !o->b97c && !o->b97c && (o->f128 >= 0x1e || !o->b660)) {
            if (o->f128 >= 0x1e && o->b660) {
                const Vec_01ff90ec *p = Pos_01ff90ec(o);
                s32 cp = o->fb50;
                s32 i;
                o->fb48 = 0;
                for (i = 0; i < 5; i++) {
                    o->slots[i].cp = cp;
                    o->slots[i].pos = *p;
                    o->slots[i].lap = Lap_01ff90ec(o);
                }
                o->b660 = 0;
            } else if (!o->b660) {
                s32 cp = o->fb50;
                const Vec_01ff90ec *p = Pos_01ff90ec(o);
                if (cp != o->slots[o->fb48].cp) {
                    if ((o->slots[o->fb48].lap == Lap_01ff90ec(o) &&
                         (*(G70_01ff90ec * *)&gTrack)->tab->cps[cp].f1c > (*(G70_01ff90ec * *)&gTrack)->tab->cps[o->slots[o->fb48].cp].f1c) ||
                        Lap_01ff90ec(o) > o->slots[o->fb48].lap) {
                        if ((*(G70_01ff90ec * *)&gTrack)->tab->cps[cp].b0 != 0 || (cp >= 2 && (*(G70_01ff90ec * *)&gTrack)->tab->f8->n - cp >= 2)) {
                            o->fb48++;
                            if (o->fb48 == 5) {
                                o->fb48 = 0;
                            }
                            o->slots[o->fb48].cp = cp;
                            o->slots[o->fb48].lap = Lap_01ff90ec(o);
                            o->slots[o->fb48].pos = *p;
                        }
                    }
                }
            }
        }
    } else {
        o->f4c->b4 = 0;
    }
    o->vel = Sub_01ff90ec(*Pos_01ff90ec(o), old);
    if (hit) {
        SubTo_01ff90ec(o->vel, push);
    }
    if (o->b121) {
        if (o->f84c) {
            if (RacerAnimator_IsTrickDone((UnkStruct_0202f828 *)o->f764)) {
                if (o->f84c >= 3) {
                    { fx32 k = 0x1000; Boost_01ff90ec(o, *(s32 *)&k); }
                } else if (o->f84c == 2) {
                    { fx32 k = 0x800; Boost_01ff90ec(o, *(s32 *)&k); }
                } else {
                    { fx32 k = 0x266; Boost_01ff90ec(o, *(s32 *)&k); }
                }
                if (o->f834 == 0) {
                    ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_RecordTricks)(o);
                }
            } else {
                Slip_01ff90ec(o, 0xc00);
            }
        } else if (o->faa8 && o->b661) {
            ((void (*)(Sub764_01ff90ec *))RacerAnimator_PlayJumpLand)(o->f764);
        }
        o->f84c = 0;
        if (o->bb62) {
            o->vel.y -= 0x1000;
        }
        if (o->f124 > 0x1e) {
            ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_JoltBody)(o);
        }
        o->b661 = 0;
    }
    Vec_01ff90ec acc = Sub_01ff90ec(o->vel, prev);
    if (o->fad0 != 2 && ((fx32 (*)(const Vec_01ff90ec *, const Vec_01ff90ec *))VEC_DotProduct)(&acc, Row_01ff90ec(&o->md8, 1)) > 0x4000 && ((fx32 (*)(const Vec_01ff90ec *, const Vec_01ff90ec *))VEC_DotProduct)(&o->vel, Row_01ff90ec(&o->md8, 1)) > 0) {
        *(MV_01ff90ec *)&o->vel = *(MV_01ff90ec *)&prev;
    }
    o->acc = acc;
    if (LenSq_01ff90ec(o->f910) != 0) {
        o->vel.x = FxMul_01ff90ec(o->vel.x, (*(Prm_01ff90ec *)&data_02105d50).p150);
        o->vel.y = FxMul_01ff90ec(o->vel.y, (*(Prm_01ff90ec *)&data_02105d50).p150);
        o->vel.z = FxMul_01ff90ec(o->vel.z, (*(Prm_01ff90ec *)&data_02105d50).p150);
        o->vel.x += o->f910.x;
        o->vel.y += o->f910.y;
        o->vel.z += o->f910.z;
        o->f910.x = 0;
        o->f910.y = 0;
        o->f910.z = 0;
    }
    ((void (*)(Racer_01ff90ec_Racer_Update *, BOOL))Racer_UpdateWallHit)(o, hit);
    ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateHoverHeight)(o);
    Mtx33_Mul((const Mtx33_01ffeb98 *)&o->m9dc, (const Mtx33_01ffeb98 *)&mtx, (Mtx33_01ffeb98 *)&o->m9dc);
    if (o->f834 == 2) {
        MI_Copy36B(&o->md8, &o->m9dc);
    } else if (o->f8c4 > (*(Prm_01ff90ec *)&data_02105d50).p14c) {
        MtxP_01ff90ec a;
        MtxP_01ff90ec b;
        MTX_Transpose33_((const fx32 *)&o->m9dc, (fx32 *)&a);
        Mtx33_Mul((const Mtx33_01ffeb98 *)&a, (const Mtx33_01ffeb98 *)&o->md8, (Mtx33_01ffeb98 *)&b);
        Mtx33_Lerp((const Mtx_01ffe95c *)&b, (const Mtx_01ffe95c *)&o->ma30, kSlideRotBlend, (Mtx_01ffe95c *)&o->ma30);
        Mtx33_Lerp((const Mtx_01ffe95c *)&(*(const MtxP_01ff90ec *)&kMtx33Identity), (const Mtx_01ffe95c *)&o->ma30, kSlideRotReturn, (Mtx_01ffe95c *)&o->ma30);
        Mtx33_Mul((const Mtx33_01ffeb98 *)&o->m9dc, (const Mtx33_01ffeb98 *)&o->ma30, (Mtx33_01ffeb98 *)&o->m9dc);
        Orthonormalize_01ff90ec(&o->m9dc);
    } else {
        Mtx33_Lerp((const Mtx_01ffe95c *)&o->m9dc, (const Mtx_01ffe95c *)&o->md8, 0x19a, (Mtx_01ffe95c *)&o->m9dc);
        *(MtxP_01ff90ec *)&o->ma30 = (*(const MtxP_01ff90ec *)&kMtx33Identity);
    }
    *(MtxP_01ff90ec *)&o->m10 = *(MtxP_01ff90ec *)&o->m9dc;
    if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48->f24 == o) {
        ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateBodyRoll)(o);
        o->f40->b2e = 0;
        o->f40->f18 = 0;
    } else {
        ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateBodyRoll)(o);
        o->f40->b2e = 1;
        o->f40->f10->bb0 = 1;
    }
    if (o->f838 == 1) {
        o->pos4 = Add_01ff90ec(*Pos_01ff90ec(o), Vec_01ff90ec(0, o->fa7c, 0));
    } else {
        o->pos4 = *Pos_01ff90ec(o);
    }
    if ((o->f838 == 3 || o->f838 == 1) && o->f764->f114 != 3 && IsIdle_01ff90ec(o->f764) && o->f834 != 2) {
        fx32 v;
        if (!o->b85a) {
            v = FX_Mul(FX_Mul(o->f8c8, 0x4000), o->f8c4);
        } else {
            v = FX_Mul(o->f8c8, (*(Prm_01ff90ec *)&data_02105d50).p148);
            v += o->f8cc;
            v = FX_Mul(FX_Mul(v, 0x4000), o->f8c4);
        }
        if ((!o->bb62 && o->f838 == 1) || !o->b120) {
            v = 0;
        }
        v = v > 0xccd ? 0xccd : (v < -0xccd ? -0xccd : v);
        fx32 w = FX_Mul(v, 0xa4);
        fx32 u = FX_Mul(o->fa54, 0xf5c);
        u += w;
        o->fa54 = u;
        if (o->f838 == 3) {
            if ((o->b858 && o->b120 && o->f8c4 > (*(Prm_01ff90ec *)&data_02105d50).p144 && !o->b85a) || o->fa5c) {
                o->fa5c++;
            }
            if (o->fa5c) {
                if (o->b858 && o->b120 && o->f8c4 > (*(Prm_01ff90ec *)&data_02105d50).p140 && !o->b85a) {
                    o->fa58 += 0x8f;
                    if (o->fa58 > 0xccd) {
                        o->fa58 = 0xccd;
                    }
                } else {
                    o->fa58 -= 0x8f;
                    if (o->fa58 <= (*(Prm_01ff90ec *)&data_02105d50).p13c) {
                        o->fa58 = 0;
                        o->fa5c = 0;
                    }
                }
            }
        }
    } else {
        o->fa54 = 0;
        o->fa5c = 0;
        o->fa58 = 0;
    }
    if (o->b85a) {
        AddTurbo_01ff90ec(o, 8);
    }
    if (sRacerShared.f10 && !IsBoost_01ff90ec(o) && !Race_IsBeforeStart((Race *)(*(G6c_01ff90ec_Racer_Update * *)&gRace))) {
        AddTurbo_01ff90ec(o, 7);
    }
    if (!o->b120) {
        AddTurbo_01ff90ec(o, 8);
    }
    if (o->f814 == 3) {
        if (o->f988) {
            o->f988--;
        }
        if (o->f988 == 0) {
            ((void (*)(Racer_01ff90ec_Racer_Update *, s32))Racer_SetDriveState)(o, 0);
        }
    }
    if (o->f924) {
        o->f924--;
    }
    if (o->f83c == 13) {
        if (o->bc50) {
            if (o->ba78) {
                o->f900 -= FX_Mul(o->f8c4, (*(Prm_01ff90ec *)&data_02105d50).p70);
            } else {
                o->f900 += FX_Mul(o->f8c4, (*(Prm_01ff90ec *)&data_02105d50).p134);
            }
        }
    } else if (o->f838 != 1) {
        if (o->ba78) {
            o->f900 -= FX_Mul(o->f8c4, (*(Prm_01ff90ec *)&data_02105d50).p138);
        } else {
            o->f900 += FX_Mul(o->f8c4, (*(Prm_01ff90ec *)&data_02105d50).p19c);
        }
    } else {
        o->f900 += FX_Mul(o->f8c4, (*(Prm_01ff90ec *)&data_02105d50).p1b0) + 0x29;
    }
    if (o->f900 > (*(Prm_01ff90ec *)&data_02105d50).p12c) {
        *(u32 *)&o->f900 -= 0x6488;
    } else if (o->f900 < (*(Prm_01ff90ec *)&data_02105d50).p128) {
        *(u32 *)&o->f900 += 0x6488;
    }
    {
        fx32 l = FX_Mul(Len_01ff90ec(Sub_01ff90ec(old, *Pos_01ff90ec(o))), 0x19a);
        if (l > (*(Prm_01ff90ec *)&data_02105d50).p124) {
            l = 0;
        }
        ((void (*)(void *, s32, s32))RacerCounters_Add)(&o->f7b4, 0, l);
        if (o->b85a) {
            ((void (*)(void *, s32, s32))RacerCounters_Add)(&o->f7b4, 1, l);
        }
    }
    if ((!o->b120 || hit) && o->b658) {
        if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48->f24 == o) {
            ((void (*)(Snd_01ff90ec *, s32, s32))ScreenFade_SetLevel)((*(Snd_01ff90ec * *)&gScreenFade), 0x7fff, 0x1f);
            ((void (*)(Snd_01ff90ec *, s32, s32, s32))ScreenFade_FadeTo)((*(Snd_01ff90ec * *)&gScreenFade), 0x7fff, 0, 0xc00);
        }
        ((void (*)(Racer_01ff90ec_Racer_Update *, bool))Racer_Respawn)(o, 1);
    } else {
        o->b658 = 0;
    }
    o->f65c++;
    {
        BOOL late = FALSE;
        if (o->fac8 == 0xf0 && !o->bacc && (*(G64_01ff90ec * *)&gGameData)->bbd5) {
            late = TRUE;
        }
        if ((!o->b120 && !o->b97c && o->f664 >= 0xb4) || o->b138 || late || o->b984) {
            o->b985 = o->b138 || late || o->b984;
            o->b984 = 0;
            if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48->f24 == o) {
                (*(Snd_01ff90ec * *)&gScreenFade)->b12 = 1;
                ((void (*)(Snd_01ff90ec *, s32, s32, s32))ScreenFade_FadeTo)((*(Snd_01ff90ec * *)&gScreenFade), 0x7fff, 0x1f, 0x2000);
            }
            o->b97c = 1;
            o->f980 = 0x1e;
        } else if (o->b97c && --o->f980 == 0) {
            if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48->f24 == o) {
                ((void (*)(Snd_01ff90ec *, s32, s32, s32))ScreenFade_FadeTo)((*(Snd_01ff90ec * *)&gScreenFade), 0x7fff, 0, 0xc00);
            }
            ((void (*)(Racer_01ff90ec_Racer_Update *, bool))Racer_Respawn)(o, 0);
            o->b97c = 0;
            (*(G6c_01ff90ec_Racer_Update * *)&gRace)->f60->OnEnd(o);
        }
    }
    if (o->fbd8) {
        o->fbd8--;
    }
    if (o->b120 && o->b97c && !o->b985) {
        if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48->f24 == o) {
            ((void (*)(Snd_01ff90ec *, s32, s32, s32))ScreenFade_FadeTo)((*(Snd_01ff90ec * *)&gScreenFade), 0x7fff, 0, 0xc00);
        }
        o->b97c = 0;
    }
    if (o->b120 == 0) {
        o->f664++;
    } else {
        o->f664 = 0;
    }
    ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateTrackProgress)(o);
    o->bb61 = ((*(G70_01ff90ec * *)&gTrack)->tab->cps[o->fb50].b5 & 4) ? 1 : 0;
    ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateLighting)(o);
    if (o->f834 == 0) {
        fx32 t = FX_Mul(o->f9b4, o->fb84);
        t += o->fb80;
        if (!o->bb70) {
            t = o->fb80 + o->fb84;
        }
        o->fb88 += FX_Mul(t - o->fb88, (*(Prm_01ff90ec *)&data_02105d50).p120);
        {
            fx32 s1 = o->fb88;
            ((s32 (*)(u32, u32, fx32 *))STAudio_SetParameter)(o->fb68, 0, &s1);
            fx32 s2 = o->fb88;
            ((s32 (*)(u32, u32, fx32 *))STAudio_SetParameter)(o->fb64, 0, &s2);
        }
        u16 vb = 0;
        u16 va = 0;
        switch (o->f81c) {
        case 0:
            if (o->b844 == 1) {
                vb = 0x960;
            } else {
                va = 0x960;
            }
            break;
        case 1:
            o->f820 = 0;
            vb = 0x960;
            o->f81c = 2;
            break;
        case 2:
            o->f820 += 0xa0;
            if (o->f820 >= 0x960) {
                o->f820 = 0x960;
                o->f81c = 3;
            }
            va = o->f820;
            vb = 0;
            break;
        case 3:
            o->f820 -= 0xa0;
            if (o->f820 <= 0) {
                o->f820 = 0;
                o->f81c = 0;
            }
            va = 0;
            vb = 0x960;
            break;
        }
        if (o->f958 > 0) {
            switch (o->f83c) {
            case 0: case 1: case 6: case 7: case 9: case 13: case 14: case 16: case 18: case 19:
                va = 10000;
                vb = 10000;
                break;
            case 11: case 12:
                va += 600;
                vb += 600;
                break;
            case 2: case 3: case 4: case 5: case 8: case 10: case 15: case 17:
                break;
            }
        }
        if (o->bacc) {
            s32 add;
            if ((*(G6c_01ff90ec_Racer_Update * *)&gRace) != NULL && (*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48 != NULL) {
                const Cam_01ff90ec_Racer_Update *cam = (*(G6c_01ff90ec_Racer_Update * *)&gRace)->f48;
                struct { fx32 x, y, z; } c;
                c.x = cam->f28.x;
                c.y = cam->f28.y;
                c.z = cam->f28.z;
                fx32 dx = Abs_01ff90ec(o->pos4.x - c.x);
                fx32 dy = Abs_01ff90ec(o->pos4.y - c.y);
                fx32 dz = Abs_01ff90ec(o->pos4.z - c.z);
                fx32 m = dx >= (dy >= dz ? dy : dz) ? dx : (dy >= dz ? dy : dz);
                if (m > 0x7d0000) {
                    add = 3000;
                    va += add;
                    vb += add;
                    o->f830 = add;
                } else if (m < 0x190000) {
                    o->f830 = 0;
                } else {
                    add = (u16)(((m - 0x190000) / (0x190000 >> 10) * 3000) >> 12);
                    va += add;
                    vb += add;
                    o->f830 = add;
                }
            } else {
                add = 600;
                va += add;
                vb += add;
                o->f830 = add;
            }
        } else {
            o->f830 = 0;
        }
        va += 90;
        if (va > 10000) {
            va = 10000;
        }
        vb += 90;
        if (vb > 10000) {
            vb = 10000;
        }
        ((s32 (*)(u32, u16))STAudio_SetVolume)(o->fb64, va);
        ((s32 (*)(u32, u16))STAudio_SetVolume)(o->fb68, vb);
        switch (o->fb78) {
        case 0:
            if (o->bb7c == 1) {
                o->bb7c = 0;
                o->fb78 = 1;
            }
            break;
        case 1:
            ((s32 (*)(u32, s32, s32))STAudio_Play)(o->fb68, 0, 0);
            ((s32 (*)(u32, s32, s32))STAudio_Play)(o->fb64, 0, 0);
            o->fb78 = 2;
            break;
        case 2:
            if (o->bb7d == 1) {
                o->bb7d = 0;
                o->fb78 = 3;
            }
            break;
        case 3:
            ((s32 (*)(u32))STAudio_Stop)(o->fb68);
            ((s32 (*)(u32))STAudio_Stop)(o->fb64);
            o->fb78 = 0;
            break;
        }
        switch (o->f818) {
        case 0:
            break;
        case 1:
            if (o->f834 == 0) {
                ((s32 (*)(u32, s32, s32))STAudio_Play)(0xcb11cc6a, 0, 1);
                ((s32 (*)(u32, s32, s32))STAudio_Play)(0x2d3924ee, 0, 1);
            }
            o->f818 = 2;
            break;
        case 2:
            break;
        case 3:
            o->f818 = 0;
            if (o->f834 == 0) {
                ((s32 (*)(u32))STAudio_Stop)(0x2d3924ee);
                ((s32 (*)(u32, s32, s32))STAudio_Play)(0x608863a6, 0, 1);
            }
            break;
        }
        ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateOpponentSound)(o);
        if (o->f82c && o->f824 > 0 && --o->f824 == 0) {
            ((void (*)(void *, u32, const Vec_01ff90ec &))AudioManager_PlayEffect3D)((*(void * *)&gAudioManager), o->f82c, Vec_01ff90ec(o->pos4));
            if (o->f828 > 0) {
                o->f824 = o->f828;
            } else {
                o->f82c = 0;
            }
        }
    }
    if (o->f834 == 2 && o->f13c) {
        NetController_AddPredictedState((NetController *)o->f6a0);
    }
    if (o->f94c) {
        o->f94c--;
        s32 t = 0x1a4 - o->f94c;
        if (t < 0x10) {
            fx32 s = ((fx32 (*)(fx32, fx32))FX_Div)(FX32_CONST_01ff90ec(t), FX32_CONST_01ff90ec(16));
            o->f770->SetScale(Vec_01ff90ec(s, s, s));
        } else if (o->f94c < 0x10) {
            fx32 s = ((fx32 (*)(fx32, fx32))FX_Div)(FX32_CONST_01ff90ec(o->f94c), FX32_CONST_01ff90ec(16));
            s += FX_Mul(SINIDX_01ff90ec((o->f94c << 15) / 16), (*(Prm_01ff90ec *)&data_02105d50).p11c);
            o->f770->SetScale(Vec_01ff90ec(s, s, s));
        } else {
            o->f770->SetScale((*(const Vec_01ff90ec *)gVecOne));
        }
        o->f770->SetTint(1);
    } else if (o->f770->b49) {
        o->f770->SetTint(0);
        if (o->f834 == 0) {
            ((s32 (*)(u32))STAudio_Stop)(0x992c03ea);
        }
    }
    if (o->f76c) {
        o->f76c->pos = o->pos4;
        o->f76c->mtx = *(MtxP_01ff90ec *)&o->m10;
    }
    {
        BOOL spark = FALSE;
        if (o->f8c4 && o->b120 && RandMax_01ff90ec(&(*(Rand_01ff90ec *)&data_0211514c), 600) == 0) {
            spark = TRUE;
        }
        if (o->f83c == 11 && o->b85a) {
            spark = FALSE;
        }
        if (spark) {
            ((void (*)(Sub764_01ff90ec *))RacerAnimator_PlayTaunt)(o->f764);
        }
    }
    ((void (*)(Sub764_01ff90ec *))RacerAnimator_Update)(o->f764);
    ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateGhost)(o);
    if (o->f960 > 0) {
        fx32 sx = 0x1000;
        fx32 sy = 0x800;
        if (o->f960 < 0x10) {
            fx32 a = ((fx32 (*)(fx32, fx32))FX_Div)(FX32_CONST_01ff90ec(0x10 - o->f960), FX32_CONST_01ff90ec(16));
            s16 s = SINIDX_01ff90ec(((0x10 - o->f960) << 15) / 16);
            fx32 u = FX_Mul(s, (*(Prm_01ff90ec *)&data_02105d50).p114);
            fx32 w = FX_Mul(a, (*(Prm_01ff90ec *)&data_02105d50).p118);
            sy += w + u;
            sx -= FX_Mul(s, (*(Prm_01ff90ec *)&data_02105d50).p110);
        }
        s32 k = 300 - o->f960;
        if (k < 0x10) {
            s32 t = 0x10 - k;
            fx32 a = ((fx32 (*)(fx32, fx32))FX_Div)(FX32_CONST_01ff90ec(t), FX32_CONST_01ff90ec(16));
            s16 s = SINIDX_01ff90ec((t << 15) / 16);
            fx32 u = FX_Mul(s, (*(Prm_01ff90ec *)&data_02105d50).p108);
            sy += FX_Mul(a, (*(Prm_01ff90ec *)&data_02105d50).p10c) - u;
            sx += FX_Mul(s, (*(Prm_01ff90ec *)&data_02105d50).pdc);
        }
        o->scale.y = FX_Mul(o->scale.y, sy);
        o->scale.x = FX_Mul(o->scale.x, sx);
        o->scale.z = FX_Mul(o->scale.z, sx);
    }
    ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateStatistics)(o);
    if ((*(G6c_01ff90ec_Racer_Update * *)&gRace)->f77c == 2 && o->fc54 > 0) {
        o->fc54 -= 0x1000;
        if (o->fc54 <= 0) {
            o->fc54 = 0;
        }
        o->f40->f14->fc = o->fc54 + 0x5a000;
        o->f40->f14->f14 = o->fc54 + 0x122000;
    }
    if (o->f838 == 3 || o->f838 == 1) {
        if (o->f838 == 3 && o->fa58 != 0) {
            MtxP_01ff90ec rot;
            fx32 k;
            switch (o->f83c) {
            case 6:
                k = 0xf000;
                break;
            case 4:
                k = 0xc000;
                break;
            default:
                k = 0x8000;
                break;
            }
            o->fa00 = Add_01ff90ec(o->pos4, Scale_01ff90ec(Scale_01ff90ec(*Row_01ff90ec(&o->m10, 1), Abs_01ff90ec(o->fa58)), k));
            RotAxis_01ff90ec(&rot, Neg_01ff90ec(*Row_01ff90ec(&o->m10, 0)), o->fa58);
            Mtx33_Mul((const Mtx33_01ffeb98 *)&o->m10, (const Mtx33_01ffeb98 *)&rot, (Mtx33_01ffeb98 *)&o->ma0c);
        } else {
            o->fa00 = o->pos4;
            *(MtxP_01ff90ec *)&o->ma0c = *(MtxP_01ff90ec *)&o->m10;
        }
        if (o->fa54 != 0) {
            MtxP_01ff90ec rot;
            RotAxis_01ff90ec(&rot, Neg_01ff90ec(*Row_01ff90ec(&o->m10, 2)), o->fa54);
            Mtx33_Mul((const Mtx33_01ffeb98 *)&o->ma0c, (const Mtx33_01ffeb98 *)&rot, (Mtx33_01ffeb98 *)&o->ma0c);
        }
    }
    if (o->fbdc) {
        Model_UpdateAnims((Model *)o->fbdc);
    }
    if (o->fbe0) {
        Model_UpdateAnims((Model *)o->fbe0);
    }
    ((void (*)(Racer_01ff90ec_Racer_Update *))Racer_UpdateAttachedProps)(o);
}
#pragma thumb reset
