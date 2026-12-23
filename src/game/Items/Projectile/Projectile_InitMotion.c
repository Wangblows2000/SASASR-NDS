// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

struct Vec_0201cf58 {
    s32 x, y, z;
    Vec_0201cf58() {}
    Vec_0201cf58(s32 ax, s32 ay, s32 az) : x(ax), y(ay), z(az) {}
};

typedef struct { s16 v[3]; } SVec_0201cf58;

typedef struct {
    u8 pad0[0xc];
    SVec_0201cf58 pos;
    u8 pad12[0x20 - 0x12];
} Ent_0201cf58;

struct Key_0201cf58 {
    s32 v;
    Key_0201cf58() {}
    bool operator==(const Key_0201cf58 &o) const { return v == o.v; }
};

struct Obj50_0201cf58 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Key_0201cf58 GetKey();
};

typedef struct {
    u8 pad0[4];
    Vec_0201cf58 f4;
    u8 pad10[0x50 - 0x10];
    Obj50_0201cf58 *f50;
    u8 pad54[0x84 - 0x54];
    s32 f84;
    s32 f88;
    s32 f8c;
    s32 f90;
    u8 pad94[0x9c - 0x94];
    s32 f9c;
    s32 fa0;
    u8 pada4[0xb0 - 0xa4];
    Vec_0201cf58 fb0;
    u8 padbc[0xd8 - 0xbc];
    s32 fd8;
    u8 fdc;
} UnkStruct_0201cf58;

typedef struct {
    u8 pad[0x7c];
    Key_0201cf58 f7c;
} Data_02104a24;

extern "C" {
extern u8 *gTrack;
extern Data_02104a24 sProjectileTuning;
s32 Track_FindNearestPathNode(void *, Vec_0201cf58 *);
void Projectile_InitMotion(UnkStruct_0201cf58 *o);
}

#pragma thumb on

static inline const SVec_0201cf58 *GetPos_0201cf58(s32 idx)
{
    return &(**(Ent_0201cf58 ***)(gTrack + 0x2658))[idx].pos;
}

static inline void ToVec_0201cf58(s32 *d, const SVec_0201cf58 *s)
{
    d[0] = s->v[0];
    d[1] = s->v[1];
    d[2] = s->v[2];
}

void Projectile_InitMotion(UnkStruct_0201cf58 *o)
{
    Vec_0201cf58 v3;
    Vec_0201cf58 v2;
    s32 d;

    o->f84 = 0x14000;
    o->f8c = 0x99a;
    o->fd8 = 0;
    switch (o->f90) {
    case 4:
        o->f9c = Track_FindNearestPathNode(gTrack, &o->f4);
        if (o->f50->GetKey() == sProjectileTuning.f7c) {
            o->f84 = *(s32 *)((u8 *)o->f50 + 0x8c4);
        }
        break;
    case 3:
        o->f9c = Track_FindNearestPathNode(gTrack, &o->f4);
        ToVec_0201cf58((s32 *)&v3, GetPos_0201cf58(o->f9c));
        o->fb0 = v3;
        o->f84 = 0x19000;
        break;
    case 0:
        o->f84 = 0;
        break;
    case 5:
        o->f84 = 0;
        break;
    case 2:
        o->f9c = Track_FindNearestPathNode(gTrack, &o->f4);
        ToVec_0201cf58((s32 *)&v2, GetPos_0201cf58(o->f9c));
        o->fb0 = v2;
        o->f84 = 0x1e000;
        if (o->f50->GetKey() == sProjectileTuning.f7c) {
            d = *(s32 *)((u8 *)o->f50 + 0x8c4);
            if (*((u8 *)o->f50 + 0xa78)) {
                d = -d;
            }
            if (o->fdc) {
                d = -d;
            }
            o->f84 += d;
        }
        o->f8c = 0x1333;
        break;
    case 1:
        o->f9c = Track_FindNearestPathNode(gTrack, &o->f4);
        o->f84 = 0x14000 >> 2;
        o->fd8 = 10;
        if (o->fa0 == 15) {
            o->fd8 = 20;
        }
        break;
    }
}
#pragma thumb reset
