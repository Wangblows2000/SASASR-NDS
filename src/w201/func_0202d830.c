// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_0202d830 {
    fx32 x;
    fx32 y;
    fx32 z;
};

struct Ent_0202d830 {
    u8 pad0[4];
    Vec_0202d830 pos;
    u8 pad10[0x34 - 0x10];
    Vec_0202d830 scale;
    u8 pad40[0x49 - 0x40];
    u8 f49;
};

struct Model_0202d830 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Get(Vec_0202d830 *p, s32 *a, s32 *b);
};

struct Sub_0202d830 {
    u8 pad0[0xc];
    Vec_0202d830 ofs;
    const Vec_0202d830 *GetOfs() const { return &ofs; }
};

struct Obj_0202d830 {
    u8 pad0[4];
    Vec_0202d830 pos;
    Sub_0202d830 sub;
    u8 pad28[0x40 - 0x28];
    Sub_0202d830 *GetSub() { return (Sub_0202d830 *)((u8 *)this + 0x10); }
    Model_0202d830 *f40;
    u8 pad44[0x7a8 - 0x44];
    Ent_0202d830 *ents[3];
};

struct Cam_0202d830 {
    u8 pad0[0x24];
    Obj_0202d830 *target;
    Vec_0202d830 pos;
};

struct G_0202d830 {
    u8 pad0[0x48];
    Cam_0202d830 *cam;
};

struct P1_0202d830 { u8 pad0[0x38]; fx32 f38; };
struct P2_0202d830 { u8 pad0[0x24]; fx32 f24; u8 pad28[0x7c - 0x28]; fx32 f7c; };
struct P3_0202d830 { u8 pad0[0x40]; fx32 f40; };

extern "C" {

extern P1_0202d830 data_02105ed0;
extern P2_0202d830 data_02105dd0;
extern P3_0202d830 data_02105d50;
extern G_0202d830 *data_027e006c;

fx32 func_020cd8e8(fx32 a, fx32 b);
void func_0202d830(Obj_0202d830 *o);

}

#define ABS_0202d830(x) ((x) < 0 ? -(x) : (x))
#define MAX_0202d830(a, b) ((a) >= (b) ? (a) : (b))

static inline fx32 Mul_0202d830(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void VecSet_0202d830(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Scale_0202d830(s32 *out, const s32 *in, fx32 s)
{
    VecSet_0202d830(out, Mul_0202d830(in[0], s), Mul_0202d830(in[1], s), Mul_0202d830(in[2], s));
}

static inline void Copy_0202d830(Vec_0202d830 *d, const Vec_0202d830 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static inline void Add_0202d830(s32 *out, const s32 *a, const s32 *b)
{
    VecSet_0202d830(out, a[0] + b[0], a[1] + b[1], a[2] + b[2]);
}

#pragma thumb on

void func_0202d830(Obj_0202d830 *o)
{
    Vec_0202d830 a;
    Vec_0202d830 res;
    Vec_0202d830 sc;
    Vec_0202d830 one;
    Vec_0202d830 cp;
    Vec_0202d830 rv;
    s32 b;
    s32 c;
    s32 i;
    fx32 s;
    fx32 dx;
    fx32 dy;
    fx32 dz;
    fx32 r;
    Cam_0202d830 *cam;

    for (i = 0; i < 3; i++) {
        if (o->ents[i] == NULL || o->ents[i]->f49 == 0) {
            continue;
        }
        o->f40->Get(&a, &b, &c);
        s = data_02105ed0.f38;
        Scale_0202d830((s32 *)&sc, (s32 *)o->GetSub()->GetOfs(), s);
        Add_0202d830((s32 *)&res, (s32 *)&a, (s32 *)&sc);
        o->ents[i]->pos = res;
        cam = data_027e006c->cam;
        if (cam->target == o) {
            VecSet_0202d830((s32 *)&one, 0x2000, 0x2000, 0x2000);
            { Ent_0202d830 *e = o->ents[i]; e->scale.x = one.x; e->scale.y = one.y; e->scale.z = one.z; }
        } else {
            cp = cam->pos;
            {
            const Vec_0202d830 *c = &cp;
            dx = c->x - o->pos.x;
            dx = ABS_0202d830(dx);
            dy = c->y - o->pos.y;
            dy = ABS_0202d830(dy);
            dz = c->z - o->pos.z;
            }
            dz = ABS_0202d830(dz);
            r = func_020cd8e8(MAX_0202d830(dx, MAX_0202d830(dy, dz)), data_02105dd0.f7c);
            if (r < data_02105d50.f40) {
                r = 0x2000;
            }
            if (r > data_02105dd0.f24) {
                r = 0x14000;
            }
            VecSet_0202d830((s32 *)&rv, r, r, r);
            { Ent_0202d830 *e = o->ents[i]; e->scale.x = rv.x; e->scale.y = rv.y; e->scale.z = rv.z; }
        }
    }
}

#pragma thumb reset
