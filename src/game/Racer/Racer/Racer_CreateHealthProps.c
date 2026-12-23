// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w1/handle.h>

typedef struct { fx32 x, y, z; } Vec_0202d678;

struct Sub_0202d678 {
    u8 pad0[0x44];
    s32 f44;
    u8 pad48[0x84 - 0x48];
    void *f84;
};

struct Unit_0202d678 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(int);
    u8 pad4[0x34 - 4];
    Vec_0202d678 scale;
    Sub_0202d678 *f40;
};

struct Params_0202d678 {
    UnkStruct_Handle4 h;
    const char *name;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 f14;
    u32 f18;
};

struct Obj_0202d678 {
    u8 pad0[0x69c];
    u8 *f69c;
    u8 pad6a0[0x7a8 - 0x6a0];
    Unit_0202d678 *units[3];
    u8 pad7b4[0x8fc - 0x7b4];
    s32 f8fc;
};

extern "C" {
extern char data_02106310[];
extern char data_0210679c[];
extern char data_02106324[];
extern char data_021067a8[];
extern char data_021067b4[];
extern void *data_027e0060;
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
Unit_0202d678 *EntityManager_CreateEntity(void *g, UnkStruct_Handle4 h, UnkStruct_Handle4 n, Params_0202d678 *p);
}

static inline UnkStruct_Handle4 Hash(const char *s) {
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline UnkStruct_Handle4 None(void) {
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

static inline void Set(u32 *d, u32 v) {
    *d = v;
}
static inline void SetScale2(Unit_0202d678 *u, const Vec_0202d678 *v) {
    u->scale.x = v->x;
    u->scale.y = v->y;
    u->scale.z = v->z;
}
static inline void SetScale(Unit_0202d678 *u, fx32 s) {
    Vec_0202d678 v;
    Set((u32 *)&v.x, s);
    Set((u32 *)&v.y, s);
    Set((u32 *)&v.z, s);
    SetScale2(u, &v);
}

#pragma thumb on
extern "C" void Racer_CreateHealthProps(Obj_0202d678 *o) {
    Params_0202d678 p;
    int i;
    p.h.v = -1;
    p.f10 = 1;
    p.f8 = 0;
    p.fc = 0;
    p.f14 = 0;
    p.f18 = 0;
    p.h.v = NameHash_FromString(&p.h, data_02106310);
    p.name = data_0210679c;
    o->units[0] = EntityManager_CreateEntity(data_027e0060, Hash(data_02106324), None(), &p);
    o->units[0]->f40->f44 = 0x1ec;
    o->units[0]->f40->f84 = o->f69c + 8;
    o->units[0]->v38(0);
    p.name = data_021067a8;
    o->units[1] = EntityManager_CreateEntity(data_027e0060, Hash(data_02106324), None(), &p);
    o->units[1]->f40->f44 = 0x1ec;
    o->units[1]->f40->f84 = o->f69c + 8;
    o->units[1]->v38(0);
    p.name = data_021067b4;
    o->units[2] = EntityManager_CreateEntity(data_027e0060, Hash(data_02106324), None(), &p);
    o->units[2]->f40->f44 = 0x1ec;
    o->units[2]->f40->f84 = o->f69c + 8;
    o->units[2]->v38(1);
    for (i = 0; i < 3; i++) {
        Vec_0202d678 v;
        Set((u32 *)&v.x, 0x2000);
        Set((u32 *)&v.y, 0x2000);
        Set((u32 *)&v.z, 0x2000);
        SetScale2(o->units[i], &v);
    }
    o->f8fc = 3;
}
#pragma thumb reset
