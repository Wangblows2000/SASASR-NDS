// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} Vec_0200ffa4;

struct Src_0200ffa4 {
    virtual void v0(Vec_0200ffa4 *, Vec_0200ffa4 *, Vec_0200ffa4 *, fx32 *);
};

typedef struct {
    u8 pad0[0x1c];
    Src_0200ffa4 *f1c;
    u8 pad20[8];
    Vec_0200ffa4 pos;
    Vec_0200ffa4 at;
    Vec_0200ffa4 up;
    fx32 fov;
    Vec_0200ffa4 dpos;
    Vec_0200ffa4 dat;
    Vec_0200ffa4 dup;
    fx32 dfov;
    s32 f78;
    s32 f7c;
    u8 f80;
    u8 pad81[3];
    fx32 f84;
    fx32 f88;
} UnkStruct_0200ffa4;

typedef struct {
    u8 pad0[0x11];
    u8 f11;
    u8 f12;
    u8 pad13[9];
    s32 f1c;
} Disp_0200ffa4;

typedef struct {
    u8 pad0[8];
    fx32 f8;
} Cfg_0200ffa4;

typedef struct {
    u8 pad0[8];
    fx32 f8;
} Cam_0200ffa4;

typedef struct {
    u8 pad0[0x2060];
    Vec_0200ffa4 pos;
    Vec_0200ffa4 at;
    Vec_0200ffa4 up;
} G_0200ffa4;

extern "C" {
extern Disp_0200ffa4 *data_021151c4;
extern Cfg_0200ffa4 data_02103ff4;
extern G_0200ffa4 *data_027e0188;
extern Cam_0200ffa4 *data_027e0098;
fx32 func_020cd8e8(fx32, fx32);
fx32 func_020ce1a4(fx32, fx32);
void func_020cdbe8(const Vec_0200ffa4 *, Vec_0200ffa4 *);
void func_02039220(Cam_0200ffa4 *);

static inline fx32 MulR(fx32 a, fx32 b) {
    return (fx32)(((s64)a * (u64)b + 0x800ULL) >> 12);
}

static inline fx32 Mul(fx32 a, fx32 b) {
    return (fx32)(((u64)(s64)a * (u64)(s64)b) >> 12);
}

static inline fx32 Spring(fx32 v, fx32 f) {
    v = func_020ce1a4(v, 0xf33);
    return v + f;
}

static inline void VecSub(const Vec_0200ffa4 *a, const Vec_0200ffa4 *b, Vec_0200ffa4 *ab) {
    ab->x = a->x - b->x;
    ab->y = a->y - b->y;
    ab->z = a->z - b->z;
}

static inline void VecAdd(const Vec_0200ffa4 *a, const Vec_0200ffa4 *b, Vec_0200ffa4 *ab) {
    ab->x = a->x + b->x;
    ab->y = a->y + b->y;
    ab->z = a->z + b->z;
}

static inline void VecScale(const Vec_0200ffa4 *v, Vec_0200ffa4 *out, fx32 s) {
    out->x = MulR(v->x, s);
    out->y = MulR(v->y, s);
    out->z = MulR(v->z, s);
}

static inline void Lerp(Vec_0200ffa4 *a, const Vec_0200ffa4 *b, fx32 t) {
    a->x = a->x + Mul(t, b->x - a->x);
    a->y = a->y + Mul(t, b->y - a->y);
    a->z = a->z + Mul(t, b->z - a->z);
}

void func_0200ffa4(UnkStruct_0200ffa4 *o) {
    fx32 t;
    Vec_0200ffa4 *at;
    G_0200ffa4 *g;
    Cam_0200ffa4 *cam;
    if (o->f80 != 0 && data_021151c4->f11 == 0 && data_021151c4->f1c == 0) {
        o->f80 = 0;
        data_021151c4->f12 = 1;
    }
    if (o->f84 > data_02103ff4.f8) {
        t = func_020ce1a4(func_020cd8e8(o->f7c << 12, o->f78 << 12) - o->f84, 0xcd);
        o->f88 = Spring(o->f88, t);
        o->f88 = func_020ce1a4(o->f88, 0x59a);
        t = o->f84 = o->f84 + o->f88;
        o->f1c->v0(&o->pos, &o->at, &o->up, &o->fov);
        at = &o->at;
        VecSub(&o->at, &o->pos, &o->at);
        func_020cdbe8(at, at);
        VecScale(&o->at, &o->at, 0x64000);
        VecAdd(&o->at, &o->pos, &o->at);
        Lerp(&o->pos, &o->dpos, t);
        Lerp(&o->at, &o->dat, t);
        Lerp(&o->up, &o->dup, t);
        o->fov = func_020ce1a4(o->fov, 0x1000 - t);
        o->fov = o->fov + func_020ce1a4(o->dfov, t);
        if (o->f7c != 0) {
            o->f7c--;
        }
    } else {
        o->f1c->v0(&o->pos, &o->at, &o->up, &o->fov);
    }
    g = data_027e0188;
    g->pos.x = o->pos.x;
    g->pos.y = o->pos.y;
    g->pos.z = o->pos.z;
    g->at.x = o->at.x;
    g->at.y = o->at.y;
    g->at.z = o->at.z;
    g->up.x = o->up.x;
    g->up.y = o->up.y;
    g->up.z = o->up.z;
    t = func_020ce1a4(o->fov, 0x47);
    cam = data_027e0098;
    cam->f8 = t;
    func_02039220(cam);
}
}

#pragma thumb reset
