// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// data: 0x021074c8-0x021074d0
#include <nitro/types.h>
#include "game/Entities/Trap.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/Entities/Prop.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Blk_02034a88 Blk_02034a88;
typedef struct E94_02034a88 E94_02034a88;
typedef struct F14_02034a88 F14_02034a88;
typedef struct G64_02034a88 G64_02034a88;
typedef struct G94_02034a88 G94_02034a88;
typedef struct Param_02034a88 Param_02034a88;
typedef struct R2_02034a88 R2_02034a88;
typedef struct R3_02034a88 R3_02034a88;
typedef struct R4_02034a88 R4_02034a88;

struct E94_02034a88 {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1c[0x28 - 0x1c];
};

struct G94_02034a88 {
    s32 cur;
    u8 pad4[8];
    E94_02034a88 *tab;
};

struct G64_02034a88 {
    u8 pad0[0xb1c];
    s32 fb1c;
};

struct R4_02034a88 {
    u8 pad0[4];
    s32 n;
};

struct R3_02034a88 {
    u8 pad0[0xc];
    R4_02034a88 *fc;
};

struct R2_02034a88 {
    u8 pad0[8];
    R3_02034a88 *f8;
};

struct F14_02034a88 {
    u8 pad0[0xd];
    u8 fd;
};

struct Blk_02034a88 {
    s32 w[9];
};

struct Param_02034a88 {
    Hash_02034a88 h;
    const char *name;
    s32 f8;
    s32 fc;
    s32 f10;
    u8 f14;
    s32 f18;
};

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(UnkRand_w13 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

struct Vec_02034a88 {
    fx32 x, y, z;
    Vec_02034a88() {}
    Vec_02034a88(fx32 ax, fx32 ay, fx32 az)
    {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    Vec_02034a88 &operator=(const Vec_02034a88 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Vec_02034a88 &operator+=(const Vec_02034a88 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

static inline fx32 Mul_02034a88(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct SVec_02034a88 {
    s16 x, y, z;
    Vec_02034a88 operator*(fx32 s) const
    {
        return Vec_02034a88(Mul_02034a88(x, s), Mul_02034a88(y, s), Mul_02034a88(z, s));
    }
};

typedef struct {
    fx32 x, y, z;
    SVec_02034a88 d;
    SVec_02034a88 dir;
    u8 pad18[8];
} Ent_02034a88_Trap_PostInit;

typedef struct {
    Ent_02034a88_Trap_PostInit *ents;
} Tab_02034a88_Trap_PostInit;

typedef struct {
    u8 pad0[0x2658];
    Tab_02034a88_Trap_PostInit *tab;
} G70_02034a88_Trap_PostInit;

struct Model_02034a88 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void GetInfo(Vec_02034a88 *a, s32 *b, s32 *c);
    u8 pad4[0xc];
    R2_02034a88 *f10;
    F14_02034a88 **f14;
    u8 pad18[0x30 - 0x18];
    fx32 f30;
    u8 pad34[0x40 - 0x34];
    u8 f40;
    u8 f41;
    u8 pad42[2];
    s32 f44;
};

struct Eff_02034a88 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Set(s32 a);
    u8 pad4[0x30];
    Vec_02034a88 scale;
    Model_02034a88 *f40;

    void SetScale(const Vec_02034a88 &v)
    {
        scale.x = v.x;
        scale.y = v.y;
        scale.z = v.z;
    }
};

struct Mgr_02034a88 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Add(void *o);
};

typedef struct {
    u8 pad0[0x60];
    Mgr_02034a88 *f60;
} G6c_02034a88_Trap_PostInit;

struct Obj_02034a88_Trap_PostInit {
    void *vt;
    Vec_02034a88 pos;
    Blk_02034a88 f10;
    Vec_02034a88 scale;
    Model_02034a88 *f40;
    u8 pad44[0xc8 - 0x44];
    fx32 fc8;
    Vec_02034a88 pos2;
    Blk_02034a88 fd8;
    Vec_02034a88 dir;
    s32 f108;
    u8 pad10c[0x120 - 0x10c];
    s32 f120;
    u8 pad124[0x138 - 0x124];
    s32 state;
    s32 kind;
    void *f140;
    void *f144;
    void *f148;
    Eff_02034a88 *f14c;
    u8 f150;
    u8 pad151[3];
    s32 f154;
};

#pragma thumb on

static inline Hash_02034a88 Mk_02034a88(const char *s)
{
    Hash_02034a88 h;
    h.v = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline Hash_02034a88 None_02034a88(void)
{
    Hash_02034a88 h;
    h.v = (u32)-1;
    return h;
}

static inline Hash_02034a88 None2_02034a88(void)
{
    return None_02034a88();
}

static inline Vec_02034a88 *Row_02034a88(Blk_02034a88 *m, int i)
{
    return (Vec_02034a88 *)&m->w[i * 3];
}

static inline Vec_02034a88 Ret_02034a88(const SVec_02034a88 &v)
{
    Vec_02034a88 r;
    ((s32 *)&r)[0] = v.x;
    ((s32 *)&r)[1] = v.y;
    ((s32 *)&r)[2] = v.z;
    return r;
}

BOOL Trap_PostInit(Obj_02034a88_Trap_PostInit *o)
{
    Vec_02034a88 tmp;
    Vec_02034a88 out1;
    Param_02034a88 prm;
    s32 out2;
    s32 out3;
    s32 k;

    if (o->state == 0) {
        o->kind = 3;
    } else if (o->state == 1) {
        if ((*(G94_02034a88 * *)&gTrackTable)->tab[(*(G94_02034a88 * *)&gTrackTable)->cur].f18 == 1)
            o->kind = 1;
        else
            o->kind = 2;
    } else if (o->state == 2) {
        o->kind = 0;
    }
    if (o->kind == 0x16)
        o->kind = 2;
    if (o->kind == 0xb)
        o->kind = 0xa;
    if (o->kind == 0x13)
        o->kind = 0x12;
    if ((*(G64_02034a88 * *)&gGameData)->fb1c == 0) {
        k = o->kind;
        if (k != 4 && k != 5 && k != 6 && k != 7)
            return FALSE;
    }

    ((void (*)(void *, Hash_02034a88, const char *))ResourceManager_LoadPackage)((*(void * *)&gResourceManager), Mk_02034a88(data_021074a0), data_021074a8);
    ((void (*)(Obj_02034a88_Trap_PostInit *, Hash_02034a88, Hash_02034a88, s32))Entity_LoadModel)(o, Mk_02034a88(data_021074a0), kTrapAssets[o->kind].a, 1);
    if ((*(Kind_02034a88 *)((u32)&kTrapAssets[o->kind])).b.v != (u32)-1) {
        Model_CreateAnimPlayer((u8 *)o->f40);
        o->f140 = ((void * (*)(Hash_02034a88, Hash_02034a88, Hash_02034a88, BOOL))ModelAnim_Load)(Mk_02034a88(data_021074a0), kTrapAssets[o->kind].b, None_02034a88(), 1);
        AnimPlayer_SetDefault((AnimPlayer *)o->f40->f10, (u32)o->f140, 0x1000, 0);
        AnimPlayer_SetFrame((u8 *)o->f40->f10, Rand32_w13(&(*(UnkRand_w13 *)&gRandom), o->f40->f10->f8->fc->n << 12));
    }
    if ((*(Kind_02034a88 *)((u32)&kTrapAssets[o->kind])).c.v != (u32)-1) {
        o->f144 = ((void * (*)(Hash_02034a88, Hash_02034a88, Hash_02034a88, BOOL))ModelAnim_Load)(Mk_02034a88(data_021074a0), kTrapAssets[o->kind].c, None2_02034a88(), 1);
    }
    if ((*(Kind_02034a88 *)((u32)&kTrapAssets[o->kind])).d.v != (u32)-1) {
        o->f148 = ((void * (*)(Hash_02034a88, Hash_02034a88, Hash_02034a88, BOOL))ModelAnim_Load)(Mk_02034a88(data_021074a0), kTrapAssets[o->kind].d, None2_02034a88(), 1);
    }

    o->f150 = 1;
    o->f154 = 0;
    switch (o->kind) {
    case 1:
    case 2:
    case 8:
    case 12:
    case 13:
        o->f108 = 0x2800;
        o->f120 = 0;
        o->state = 1;
        Trap_PlaceOnTrack((Obj_0203504c *)o);
        break;
    case 10:
    case 11:
        o->f108 = 0xa66;
        o->f120 = 2;
        o->state = 1;
        Trap_PlaceOnTrack((Obj_0203504c *)o);
        break;
    case 3:
        o->f150 = 0;
        o->state = 0;
        break;
    case 0:
    case 19: {
        s32 i = Track_FindNearestPathNode((Track *)(*(G70_02034a88_Trap_PostInit * *)&gTrack), (Vec_020339e8 *)&o->pos);
        o->pos = *(Vec_02034a88 *)&(*(G70_02034a88_Trap_PostInit * *)&gTrack)->tab->ents[i];
        o->dir = Ret_02034a88((*(G70_02034a88_Trap_PostInit * *)&gTrack)->tab->ents[i].dir);
        tmp = *Row_02034a88(&o->f10, 2);
        if (((s32 (*)(Vec_02034a88 *, Vec_02034a88 *))VEC_DotProduct)(&tmp, &o->dir) > 0)
            o->f108 = 0x01ceba5e;
        o->state = 2;
        Trap_PlaceOnTrack((Obj_0203504c *)o);
        break;
    }
    case 9:
        o->f108 = 0x2800;
        o->f120 = 3;
        o->state = 1;
        break;
    case 20:
    case 21:
        o->f108 = 0x2800;
        o->f120 = 0;
        o->state = 1;
        Trap_PlaceOnTrack((Obj_0203504c *)o);
        break;
    case 18:
        o->f108 = 0x2800;
        o->f120 = 0;
        o->state = 1;
        Trap_PlaceOnTrack((Obj_0203504c *)o);
        break;
    default:
        o->state = 3;
        break;
    }

    RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)o->f40, 1);
    o->f40->f44 = 0x11f;
    o->f40->GetInfo(&out1, &out2, &out3);
    k = o->kind;
    if (k == 4) {
        o->fc8 = FX_Mul(out2, 0x1e66);
    } else if (k == 6 || k == 7) {
        o->fc8 = FX_Mul(out2, 0x14cd);
    } else if (k == 20 || k == 21) {
        o->fc8 = FX_Mul(out2, 0x59a);
    } else if (k == 14 || k == 15) {
        o->fc8 = FX_Mul(out2, 0x800);
    } else if (k == 0) {
        o->fc8 = FX_Mul(out2, 0x1000);
        s32 i = Track_FindNearestPathNode((Track *)(*(G70_02034a88_Trap_PostInit * *)&gTrack), (Vec_020339e8 *)&o->pos);
        o->pos += (*(G70_02034a88_Trap_PostInit * *)&gTrack)->tab->ents[i].d * o->fc8;
    } else {
        o->fc8 = FX_Mul(out2, 0xc00);
    }

    o->f14c = 0;
    if (o->kind == 10) {
        Model_02034a88 *m;
        o->fc8 = FX_Mul(o->fc8, 0x1a66);
        o->scale = Vec_02034a88(0x1a66, 0x1a66, 0x1a66);
        m = o->f40;
        m->f40 = 1;
        m->f41 = 1;
    } else if (o->kind == 3) {
        o->scale = Vec_02034a88(0x1a66, 0x1a66, 0x1a66);
        o->f40->f30 = FX_Mul(o->f40->f30, 0x7000);
    } else if (o->kind == 0 || o->kind == 0x12) {
        prm.h.v = (u32)-1;
        prm.f10 = 1;
        prm.f8 = 0;
        prm.fc = 0;
        prm.f14 = 0;
        prm.f18 = 0;
        prm.h.v = NameHash_FromString(&prm.h, (const s8 *)data_021074a0);
        prm.name = o->kind == 0 ? data_021074b8 : data_021074c0;
        prm.f14 = 1;
        /* "Prop" (0x021074c8) must be a literal: through a named object the address load moves below the f14 store. */
        o->f14c = ((Eff_02034a88 * (*)(void *, Hash_02034a88, Hash_02034a88, Param_02034a88 *))EntityManager_CreateEntity)((*(void * *)&data_027e0060), Mk_02034a88("Prop"), None2_02034a88(), &prm);
        o->f14c->f40->f44 = 0xcd;
        o->f14c->Set(0);
        (*o->f14c->f40->f14)->fd = 1;
        if (o->kind == 0x12) {
            o->f14c->SetScale(Vec_02034a88(0xa000, 0xa000, 0xa000));
        }
    } else if ((u32)(o->kind - 5) <= 2) {
        o->f40->f44 = 0x19a;
    }

    o->pos2 = o->pos;
    o->fd8 = o->f10;
    Trap_Reset((Trap *)o);
    (*(G6c_02034a88_Trap_PostInit * *)&gRace)->f60->Add(o);
    return TRUE;
}

#pragma thumb reset
