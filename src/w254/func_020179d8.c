// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_020179d8 {
    u32 v;
};

struct Vec_020179d8 {
    fx32 x;
    fx32 y;
    fx32 z;
    Vec_020179d8() {}
    Vec_020179d8(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_020179d8 operator-(const Vec_020179d8 &o) const
    {
        return Vec_020179d8(x - o.x, y - o.y, z - o.z);
    }
};

struct Ent_020179d8 {
    Vec_020179d8 pos;
    u8 padc[0x1a - 0xc];
    u16 node : 5;
    u16 f1a_rest : 11;
    u8 pad1c[0x20 - 0x1c];
};

struct EntTab_020179d8 {
    Ent_020179d8 *ents;
};

struct Course_020179d8 {
    u8 pad0[0x2658];
    EntTab_020179d8 *tab;
};

struct Racer_020179d8 {
    u32 f0;
    Vec_020179d8 pos;
    u8 pad10[0xb50 - 0x10];
    s32 node;
};

struct Race_020179d8 {
    u8 pad0[0x774];
    s32 nRacers;
};

struct Target_020179d8 {
    u32 f0;
    Vec_020179d8 pos;
};

struct Obj_020179d8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void Kill(s32 a);
    Vec_020179d8 pos;
    u8 pad10[0x50 - 0x10];
    Hash_020179d8 f50;
    Target_020179d8 *target;
    s32 group;
    s32 node;
    Vec_020179d8 dir1;
    Vec_020179d8 dir2;
    Vec_020179d8 pos2;
};

extern "C" {

extern void *data_027e0060;
extern Race_020179d8 *data_027e006c;
extern Racer_020179d8 *data_027e0074[];
extern Course_020179d8 *data_027e0070;

Target_020179d8 *func_0200f6dc(void *s, Hash_020179d8 key);
fx32 func_020cdacc(const Vec_020179d8 *a, const Vec_020179d8 *b);
void func_02028bfc(Racer_020179d8 *r, Vec_020179d8 *a, Vec_020179d8 *b);
void func_020179d8(Obj_020179d8 *o);

}

#define MAX_020179d8(a, b) ((a) >= (b) ? (a) : (b))

static inline s32 Abs_020179d8(s32 x)
{
    return x < 0 ? -x : x;
}

static inline s32 Dist_020179d8(const Vec_020179d8 *a, const Vec_020179d8 *b)
{
    s32 dx = Abs_020179d8(((const int *)a)[0] - ((const int *)b)[0]);
    s32 dy = Abs_020179d8(((const int *)a)[1] - ((const int *)b)[1]);
    s32 dz = Abs_020179d8(((const int *)a)[2] - ((const int *)b)[2]);
    return MAX_020179d8(dx, MAX_020179d8(dy, dz));
}

static inline void Sub_020179d8(const Vec_020179d8 *a, const Vec_020179d8 *b, Vec_020179d8 *out)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

#pragma thumb on

void func_020179d8(Obj_020179d8 *o)
{
    s32 i;
    if (o->target == 0 && o->f50.v != 0xffffffff) {
        o->target = func_0200f6dc(data_027e0060, o->f50);
        if (o->target == 0 || o->group == -1) {
            o->Kill(0);
            return;
        }
    }
    for (i = 0; i < data_027e006c->nRacers; i++) {
        Racer_020179d8 *r = data_027e0074[i];
        Ent_020179d8 *ents = data_027e0070->tab->ents;
        if (o->node == ents[r->node].node) {
            if (Dist_020179d8(&r->pos, &o->pos) < 0x1f4000) {
                Vec_020179d8 d = r->pos - ents[o->group].pos;
                if (func_020cdacc(&d, &o->dir1) > 0) {
                    Vec_020179d8 d2 = data_027e0074[i]->pos - o->pos2;
                    if (func_020cdacc(&d2, &o->dir2) > 0) {
                        func_02028bfc(data_027e0074[i], &o->pos, &o->target->pos);
                    }
                }
            }
        }
    }
}

#pragma thumb reset
