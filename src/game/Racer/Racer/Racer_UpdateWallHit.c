// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

static inline fx32 FxMul_01ffd0b0(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

typedef struct { fx32 x, y, z; } Vec_01ffd0b0;
typedef struct { Vec_01ffd0b0 r[3]; } Mtx_01ffd0b0;

static inline void Scale_01ffd0b0(s32 *o, const Vec_01ffd0b0 *v, fx32 s)
{
    fx32 rz = FxMul_01ffd0b0(v->z, s);
    fx32 ry = FxMul_01ffd0b0(v->y, s);
    fx32 rx = FxMul_01ffd0b0(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void CopyC_01ffd0b0(s32 *o, const s32 *v)
{
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
}

static inline void ScaleCopy_01ffd0b0(Vec_01ffd0b0 *out, const Vec_01ffd0b0 *v, fx32 d)
{
    Vec_01ffd0b0 t;
    CopyC_01ffd0b0((s32 *)&t, (const s32 *)v);
    t.x = FxMul_01ffd0b0(t.x, d);
    t.y = FxMul_01ffd0b0(t.y, d);
    t.z = FxMul_01ffd0b0(t.z, d);
    *out = t;
}

static inline void Sub_01ffd0b0(s32 *o, const Vec_01ffd0b0 *a, const Vec_01ffd0b0 *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

typedef struct {
    u8 pad0[0x10];
    Mtx_01ffd0b0 mtx;
    u8 pad34[0xd8 - 0x34];
    Mtx_01ffd0b0 mtx2;
    u8 padfc[0x12c - 0xfc];
    Vec_01ffd0b0 f12c;
    u8 pad138[0x13c - 0x138];
    s32 f13c;
    u8 pad140[0x834 - 0x140];
    s32 f834;
    u8 pad838[0x83c - 0x838];
    s32 f83c;
    u8 pad840[0x85a - 0x840];
    u8 f85a;
    u8 pad85b[0x86c - 0x85b];
    s32 f86c;
    u8 pad870[0x8c4 - 0x870];
    s32 f8c4;
    s32 f8c8;
    u8 pad8cc[0x904 - 0x8cc];
    u8 f904;
    u8 pad905[0x908 - 0x905];
    s32 f908;
    s32 f90c;
    u8 pad910[0x928 - 0x910];
    s32 f928;
    u8 pad92c[0x930 - 0x92c];
    s32 f930;
    u8 pad934[0x9bc - 0x934];
    u8 f9bc;
    u8 pad9bd[0xa60 - 0x9bd];
    Vec_01ffd0b0 fa60;
} Obj_01ffd0b0;

struct Mgr_01ffd0b0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Hit(Obj_01ffd0b0 *o);
};

typedef struct { u8 pad0[0x24]; Obj_01ffd0b0 *f24; } Cam_01ffd0b0;
typedef struct {
    u8 pad0[0x48];
    Cam_01ffd0b0 *f48;
    u8 pad4c[0x60 - 0x4c];
    Mgr_01ffd0b0 *f60;
    u8 pad64[0x77c - 0x64];
    s32 f77c;
} G_01ffd0b0;

typedef struct {
    u8 pad0[0x50];
    fx32 f50;
    fx32 f54;
    fx32 f58;
    s32 f5c;
    s32 f60;
} Prm_01ffd0b0;

typedef struct {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    u8 padc[0x18 - 0xc];
} Ent_01ffd0b0;

extern "C" {
extern G_01ffd0b0 *gRace;
extern Prm_01ffd0b0 data_02105d50;
extern Ent_01ffd0b0 kCharacters[];
void Vehicle_UpdateWallCollision(Obj_01ffd0b0 *o, s32 *a, s32 *b, s32 *c, s32 mode);
void VEC_CrossProduct(const Vec_01ffd0b0 *a, const Vec_01ffd0b0 *b, Vec_01ffd0b0 *out);
void VEC_Normalize(const Vec_01ffd0b0 *a, Vec_01ffd0b0 *b);
fx32 VEC_DotProduct(const Vec_01ffd0b0 *a, const Vec_01ffd0b0 *b);
fx32 FX_Mul(fx32 a, fx32 b);
void Racer_SpinOutFromNormal(Obj_01ffd0b0 *o, Vec_01ffd0b0 *v, s32 *k);
void Rumble_PlayHeavyHit(void);
void Rumble_PlayLightHit(void);
void STAudio_Play(u32 snd, s32 a, s32 b);
void Racer_UpdateWallHit(Obj_01ffd0b0 *o);
}

static inline const Ent_01ffd0b0 *GetEnt_01ffd0b0(s32 i)
{
    return &kCharacters[i];
}

#pragma thumb on

void Racer_UpdateWallHit(Obj_01ffd0b0 *o)
{
    Vec_01ffd0b0 n;
    Vec_01ffd0b0 v;
    s32 a;
    s32 b;
    s32 c;
    s32 mode;
    fx32 d;

    mode = 0;
    if (o->f85a) {
        if (o->f8c8 > data_02105d50.f60) {
            mode = 8;
        } else {
            mode = 2;
        }
    }
    c = GetEnt_01ffd0b0(o->f83c)->f8;
    b = GetEnt_01ffd0b0(o->f83c)->f4;
    a = 0x14000;
    Vehicle_UpdateWallCollision(o, &a, &b, &c, mode);
    if (o->f13c != 0 && o->f8c4 > data_02105d50.f5c) {
    o->f904 = 1;
    o->f9bc = 1;
    {
        const Mtx_01ffd0b0 *mp = &o->mtx;
        VEC_CrossProduct(&o->fa60, &mp->r[1], &n);
    }
    if (n.x == 0 && n.y == 0 && n.z == 0) {
        return;
    }
    VEC_Normalize(&n, &n);
    {
        const Vec_01ffd0b0 *src = &o->f12c;
        v.x = src->x;
        v.y = src->y;
        v.z = src->z;
    }
    {
        Vec_01ffd0b0 p;
        Vec_01ffd0b0 s;
        const Mtx_01ffd0b0 *mp = &o->mtx2;
        const Vec_01ffd0b0 *row = &mp->r[1];
        d = VEC_DotProduct(&v, row);
        ScaleCopy_01ffd0b0(&p, row, d);
        Sub_01ffd0b0((s32 *)&s, &v, &p);
        v = s;
    }
    VEC_Normalize(&v, &v);
    d = VEC_DotProduct(&n, &v);
    if (o->f8c4 > 0x9000 && (d < 0 ? -d : d) < 0x8cd && o->f908 == 0) {
        s32 k = 0x8000;
        Racer_SpinOutFromNormal(o, &v, &k);
        if (gRace->f48->f24 == o) {
            Rumble_PlayHeavyHit();
        }
    } else {
        if (gRace->f48->f24 == o) {
            Rumble_PlayLightHit();
        }
        {
            Vec_01ffd0b0 t1;
            Vec_01ffd0b0 t2;
            Vec_01ffd0b0 t3;
            fx32 s = FX_Mul(0x1400, VEC_DotProduct(&v, &o->fa60));
            Scale_01ffd0b0((s32 *)&t1, &v, s);
            o->fa60.x -= t1.x;
            o->fa60.y -= t1.y;
            o->fa60.z -= t1.z;
            Scale_01ffd0b0((s32 *)&t2, &v, data_02105d50.f58);
            o->fa60.x += t2.x;
            o->fa60.y += t2.y;
            o->fa60.z += t2.z;
            {
                const Mtx_01ffd0b0 *mp = &o->mtx2;
                const Vec_01ffd0b0 *row = &mp->r[1];
                Scale_01ffd0b0((s32 *)&t3, row, data_02105d50.f54);
            }
            o->fa60.x -= t3.x;
            o->fa60.y -= t3.y;
            o->fa60.z -= t3.z;
        }
        o->f90c = 0x14;
        o->fa60.x = FxMul_01ffd0b0(o->fa60.x, data_02105d50.f50);
        o->fa60.y = FxMul_01ffd0b0(o->fa60.y, data_02105d50.f50);
        o->fa60.z = FxMul_01ffd0b0(o->fa60.z, data_02105d50.f50);
        if (o->f834 == 0) {
            STAudio_Play(0xc8613a90, 0, 0);
        }
        if (o->f930 == 0) {
            if (gRace->f77c == 2) {
                o->f928 += 100;
                if (o->f928 > 10000) {
                    o->f928 = 10000;
                }
                if (o->f928 < 0) {
                    o->f928 = 0;
                }
            }
            o->f930 = 60;
        }
        o->f86c = 0;
    }
    gRace->f60->Hit(o);
    } else {
        o->f904 = 0;
    }
}

#pragma thumb reset
