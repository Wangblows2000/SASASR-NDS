// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

struct Vec_02030384 {
    fx32 x, y, z;
    Vec_02030384() {}
    Vec_02030384(fx32 a, fx32 b, fx32 c) { x = a; y = b; z = c; }
    void operator=(const Vec_02030384 &v) { x = v.x; y = v.y; z = v.z; }
};

struct Mtx33_02030384 {
    fx32 m[9];
};

/* Per-mode race rules object (vtable owner of f60). */
struct Rules_02030384 {
    virtual void v0();
    virtual void v1();
    virtual void Init();
    virtual void PostLoad();
    virtual void Start();
};

/* Allocation views used while constructing the rules object. */
struct RulesMem_02030384 {
    const void *vt;
};

struct Snd_02030384 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(u16 a);
    virtual void v19();
    virtual void v1a(u32 a);
    virtual void v1b();
    virtual void v1c(s32 a);
};

struct Model_02030384 {
    u8 pad0[0x20];
    Vec_02030384 *pos;
    Mtx33_02030384 *rot;
    Vec_02030384 *scale;
    u8 pad2c[0x2f - 0x2c];
    u8 f2f;
    u8 pad30[0x5c - 0x30];
    BOOL (*f5c)(void);
    s32 f60;
    s32 (*f64)(void);
    s32 f68;
    void SetVisible(BOOL (*f)(void), s32 a) { f5c = f; f60 = a; }
    void SetColor(s32 (*f)(void), s32 a) { f64 = f; f68 = a; }
    void SetTransform(Vec_02030384 *p, Mtx33_02030384 *r, Vec_02030384 *s) { pos = p; rot = r; scale = s; }
};

struct CamSt_02030384 {
    u8 pad0[9];
    u8 f9;
    u8 padA[0x10 - 0xa];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1c;
};

struct Cam_02030384 {
    u8 pad0[4];
    CamSt_02030384 *f4;
};

struct Racer_02030384 {
    u8 pad0[0x83c];
    s32 f83c;
};

struct Names_02030384 {
    u8 pad0[0x60];
    u16 racer[20];
    u16 track[1];
};

struct Grid_02030384 {
    u8 pad0[0x58];
    s32 f58[8];
    s32 f78[8];
    s32 f98[8];
};

struct Config_02030384 {
    u8 pad0[0x174];
    Names_02030384 names;
    u8 pad1[0xacc - 0x174 - sizeof(Names_02030384)];
    u8 padacc[0xb08 - 0xacc];
    u32 fb08;
    s32 fb0c;
    u8 padb10[0xb18 - 0xb10];
    s32 fb18;
    s32 fb1c;
    u8 padb20[4];
    s32 fb24[8];
    s32 fb44[8];
    s32 fb64[8];
    s32 fb84;
    s32 fb88;
    s32 fb8c;
    s32 fb90;
    u8 padb94[0xbcd - 0xb94];
    u8 fbcd;
    u8 padbce;
    u8 fbcf;
    u8 padbd0[2];
    u8 fbd2;
    u8 padbd3[5];
    s32 fbd8;
};

struct Event_02030384 {
    u8 pad0[0x18];
    s32 type;
    s32 f1c;
    u8 pad20[4];
    u8 f24;
    u8 pad25[3];
};

struct Events_02030384 {
    s32 cur;
    u8 pad4[8];
    Event_02030384 *tab;
};

struct Track_02030384 {
    u8 pad0[0x50];
    u32 f50;
};

struct Light_02030384 {
    u8 pad0[0xe];
    u16 fe;
};

struct RacerParams_02030384 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    RacerParams_02030384() { f0 = 0; f4 = 0; f8 = 0; fc = 0; f10 = 0; }
};

struct LoadParams_02030384 {
    UnkStruct_Handle4 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    u8 f14;
    s32 f18;
    LoadParams_02030384() { *(s32 *)&f0 = -1; f8 = 0; fc = 0; f10 = 1; f14 = 0; f18 = 0; }
};

struct Scene_02030384 {
    u8 pad0[4];
    Model_02030384 *f4;
    u8 pad8[4];
    Vec_02030384 fc;
    Mtx33_02030384 f18;
    Vec_02030384 f3c;
    Cam_02030384 *f48;
    void *f4c;
    void *f50;
    void *f54;
    void *f58;
    void *f5c;
    Rules_02030384 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    s32 f778;
    s32 f77c;
    s32 f780;
    u8 f784;
    u8 f785;
    u8 pad786[2];
    s32 f788;
    u8 f78c;
    u8 f78d;
    u8 pad78e[0x794 - 0x78e];
    u8 f794;
    u8 pad795[0x79c - 0x795];
    u32 f79c;
    s32 f7a0;
    u8 pad7a4[4];
    s32 f7a8;
    u8 pad7ac[0x7c4 - 0x7ac];
    s32 f7c4;
    u8 f7c8;
    u8 pad7c9[3];
    s32 f7cc;
};

extern "C" {
extern Track_02030384 *data_027e0070;
extern Config_02030384 *data_027e0064;
extern void *data_027e0060;
extern Racer_02030384 *data_027e0074[];
extern Events_02030384 *data_027e0094;
extern void *data_027e018c;
extern void *data_027e0188;
extern Scene_02030384 *data_027e006c;
extern u8 data_02105190[];
extern u8 data_02105210[];
extern u8 data_021059b4[];
extern char data_02106d5c[];
extern char data_02106d64[];
extern char data_02106d6c[];
extern char data_02106d74[];
extern void *data_021145cc;
extern void *data_021145c4;
extern const Mtx33_02030384 data_020ec77c;
extern Light_02030384 *data_02115114;
extern void *data_02114ec4;
extern void *data_02118ba8;

void func_0203c4e0(void);
void *func_02038328(u32 size);
void *func_020216f4(void *);
void *func_020218c4(void *);
void *func_02021b24(void *);
void *func_02021d04(void *);
void *func_020222d8(void *);
void *func_020225c4(void *);
void *func_020227bc(void *);
void *func_020229e4(void *);
void *func_02022f20(void *);
void *func_020233b0(void *);
void *func_020239a0(void *);
void *func_02023e50(void *);
void *func_020242e0(void *);
void *func_02036678(void *);
Track_02030384 *func_020343c8(Events_02030384 *t, s32 id);
void func_020150d0(void *names, u16 *id);
Track_02030384 *func_02034340(Events_02030384 *t, u32 a, u32 b);
void *func_020082f0(void *);
s32 func_02042fb8(void *);
void *func_02008e40(void *);
void *func_02006db4(void *);
void *func_0200d8b8(void *);
void *func_0200c67c(void *);
u32 func_0203b000(UnkStruct_Handle4 *h, const char *s);
Racer_02030384 *func_0200f174(void *g, UnkStruct_Handle4 h, UnkStruct_Handle4 n, RacerParams_02030384 *p);
void func_0201fc98(void *, s32 n);
extern void *data_02114d7c;
void func_02007210(void *, Racer_02030384 *);
void func_0202c554(Racer_02030384 *, s32);
s32 func_02042fb4(void *);
s32 func_02042ecc(void *);
void *func_02043154(void *);
void func_020428d0(void *, s32);
void func_02007214(void *);
void func_02027278(Racer_02030384 *, s32);
void func_02007af4(void *, u32, s32);
Cam_02030384 *func_0200fdfc(void *);
void func_020104b8(Cam_02030384 *, Racer_02030384 *);
BOOL func_02005f1c(void *, UnkStruct_Handle4, UnkStruct_Handle4);
void *func_020383d0(UnkStruct_Handle4 a, const char *b, u32 c, UnkStruct_Handle4 d, u8 e, u8 f);
Model_02030384 *func_02039478(void *res, ...);
void func_02039b7c(void *, void *, s32);
void func_020051b0(void *, void *);
BOOL func_02031d88(void);
s32 func_02031e20(void);
void func_0200f2e4(void *g, UnkStruct_Handle4 a, UnkStruct_Handle4 b, void *cb, s32 group);
void func_0202dcf4(Racer_02030384 *);
void func_02039444(Light_02030384 *, const Vec_02030384 *, u16);
void func_020260b4(Racer_02030384 *);
void func_02033a64(Track_02030384 *);
void func_020103c4(Cam_02030384 *, s32, s32);
void func_020104d0(Cam_02030384 *);
void func_02007960(void *, s32);
void func_020075b4(void *);
void func_020071c4(void *);
void func_0200780c(void *);
void *func_0203b9e0(void *);
void func_02032050(void *, void *);
void func_02032088(void *, void *);
void func_0204276c(void *, s32, void (*)(void *, void *));
void func_02042760(void *, s32, void (*)(void *, void *));
s32 func_02042f34(void *);
void func_0205f040(void *, u32);
Snd_02030384 *func_0205e478(void);
void func_02033c4c(Track_02030384 *);
}

#pragma thumb on

static inline UnkStruct_Handle4 Hash(const char *s)
{
    UnkStruct_Handle4 h;
    h.v = func_0203b000(&h, s);
    return h;
}

static inline UnkStruct_Handle4 None(void)
{
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

static inline void *New(u32 size, void *(*ctor)(void *))
{
    void *p = func_02038328(size);
    if (p != NULL) {
        p = ctor(p);
    }
    return p;
}

static inline void *NewRaw(u32 size, const void *vt)
{
    RulesMem_02030384 *p = (RulesMem_02030384 *)func_02038328(size);
    if (p != NULL) {
        p->vt = vt;
    }
    return p;
}

static inline void *NewBase239a0(const void *vt)
{
    RulesMem_02030384 *p = (RulesMem_02030384 *)func_02038328(0x14);
    if (p != NULL) {
        func_020239a0(p);
        p->vt = vt;
    }
    return p;
}

static inline BOOL IsMode2(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

static inline void UseTrackName(Names_02030384 *n, s32 i)
{
    func_020150d0(n, &n->track[i]);
}

static inline void UseRacerName(Names_02030384 *n, s32 i)
{
    func_020150d0(n, &n->racer[i]);
}


/* Reads the config pointer through an integer address. The plain global gives
 * the same instructions here, but CW then keeps &data_027e018c instead of
 * &data_027e0070 in r6 from the function entry. */
static inline Config_02030384 *Config(void)
{
    return *(Config_02030384 **)((u32)&data_027e0064);
}

static inline Event_02030384 *CurEvent(void)
{
    return &data_027e0094->tab[data_027e0094->cur];
}

static inline void SetVec(s32 *v, fx32 s)
{
    v[0] = s;
    v[1] = s;
    v[2] = s;
}

extern "C" void func_02030384(Scene_02030384 *o)
{
    s32 i;
    BOOL ok;
    Racer_02030384 *found;

    func_0203c4e0();
    o->f7a8 = 0;
    o->f7c4 = 0;
    o->f7c8 = 0;
    o->f7cc = 0;
    data_027e0064->fbcd = 1;
    switch (data_027e0064->fb08) {
    case 0:
    default:
        data_027e0064->fbcd = 0;
        o->f60 = (Rules_02030384 *)NewRaw(0x10, data_02105190);
        break;
    case 1:
        data_027e0064->fbcd = 0;
        data_027e0064->fb18 = 0;
        data_027e0064->fb1c = 0;
        o->f60 = (Rules_02030384 *)NewRaw(0xc, data_02105210);
        break;
    case 2:
        data_027e0064->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x214, func_020216f4);
        break;
    case 3:
        data_027e0064->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x218, func_020218c4);
        break;
    case 4:
        o->f60 = (Rules_02030384 *)New(0x214, func_02021b24);
        break;
    case 5:
        o->f60 = (Rules_02030384 *)New(0x230, func_02021d04);
        break;
    case 6:
        o->f60 = (Rules_02030384 *)New(0x214, func_020222d8);
        break;
    case 7:
        data_027e0064->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x21c, func_020225c4);
        break;
    case 8:
        o->f60 = (Rules_02030384 *)New(0x214, func_020227bc);
        break;
    case 9:
        o->f60 = (Rules_02030384 *)New(0x25c, func_020229e4);
        break;
    case 10:
        o->f60 = (Rules_02030384 *)New(0x234, func_02022f20);
        break;
    case 11:
        o->f60 = (Rules_02030384 *)New(0x220, func_020233b0);
        break;
    case 15:
        o->f60 = (Rules_02030384 *)NewBase239a0(data_021059b4);
        break;
    case 12:
        o->f60 = (Rules_02030384 *)NewBase239a0(data_021059b4);
        break;
    case 13:
        o->f60 = (Rules_02030384 *)New(0x14, func_02023e50);
        break;
    case 14:
        o->f60 = (Rules_02030384 *)New(0x34, func_020242e0);
        break;
    case 16:
        o->f60 = (Rules_02030384 *)New(0x22c, func_02036678);
        break;
    }
    o->f60->Init();
    if (data_027e0064->fb84 != 0) {
        data_027e0070 = func_020343c8(data_027e0094, data_027e0064->fb84);
        UseTrackName(&data_027e0064->names, data_027e0064->fbd8);
    } else {
        data_027e0070 = func_02034340(data_027e0094, data_027e0064->fb88, data_027e0064->fb8c);
    }
    {
    RacerParams_02030384 rp;
    o->f50 = New(0x3c, func_020082f0);
    o->f78c = 0;
    o->f78d = 1;
    o->f794 = func_02042fb8(data_027e018c) ? FALSE : TRUE;
    o->f54 = func_02042fb8(data_027e018c) == 0 ? NULL : New(0x44, func_02008e40);
    o->f4c = New(0x120, func_02006db4);
    o->f58 = New(0xb4, func_0200d8b8);
    o->f5c = New(8, func_0200c67c);
    o->f774 = data_027e0064->fb0c;
    o->f778 = data_027e0064->fb08;
    for (i = 0; i < o->f774; i++) {
        rp.f0 = Config()->fb24[i];
        if (rp.f0 == 2) {
            Config()->fbcf = 0;
        }
        {
            Grid_02030384 *gr = (Grid_02030384 *)&data_027e0064->padacc;
            rp.f4 = gr->f78[i];
            rp.f8 = i;
            rp.fc = gr->f98[i];
        }
        if (data_027e0064->fb08 == 1) {
            rp.f10 = 1;
        }
        data_027e0074[i] = func_0200f174(data_027e0060, Hash(data_02106d5c), None(), &rp);
    }
    }
    func_0201fc98(data_02114d7c, o->f774);
    found = 0;
    ok = FALSE;
    for (i = 0; i < o->f774; i++) {
        if (data_027e0064->fb24[i] == 0) {
            /* volatile: the id is loaded before the names pointer is built */
            s32 id = *(volatile s32 *)&data_027e0074[i]->f83c;
            UseRacerName(&data_027e0064->names, id);
            found = data_027e0074[i];
            func_02007210(o->f4c, found);
            ok = TRUE;
            break;
        }
    }
    if (!ok) {
        i = 0;
        func_02007210(o->f4c, data_027e0074[0]);
        func_0202c554(data_027e0074[0], 1);
    }
    o->f77c = 1;
    o->f784 = data_027e0064->fbcf;
    if (o->f784 == 0) {
        if (func_02042fb8(data_027e018c)) {
            o->f77c = 0;
            if (func_02042fb4(data_027e018c) || func_02042ecc(data_027e018c)) {
                func_020428d0(func_02043154(data_027e018c), 0xc9);
                o->f7a0 = 0;
            } else {
                func_020428d0(func_02043154(data_027e018c), 0xca);
            }
        } else {
            s32 j;
            func_02007214(o->f4c);
            o->f77c = 1;
            for (j = 0; j < data_027e006c->f774; j++) {
                func_02027278(data_027e0074[j], 1);
            }
        }
    }
    o->f780 = 0xb4;
    o->f785 = 0;
    func_02007af4(o->f4c, 10, 0);
    func_02007af4(o->f4c, 12, 0);
    o->f60->PostLoad();
    func_02007af4(o->f4c, 8, 0);
    o->f48 = (Cam_02030384 *)New(0x8c, (void *(*)(void *))func_0200fdfc);
    func_020104b8(o->f48, data_027e0074[i]);
    {
        LoadParams_02030384 lp;
        BOOL sky = FALSE;
        if (func_02005f1c(data_021145cc, Hash(data_02106d6c), Hash(data_02106d64)) && !data_027e0064->fbd2) {
            sky = TRUE;
        }
        if (sky) {
            void *res = func_020383d0(Hash(data_02106d6c), data_02106d64, 0, None(), 0, 0);
            o->f4 = func_02039478(res);
            func_02039b7c(data_027e0188, o->f4, 0);
            if (res != NULL) {
                func_020051b0(data_021145c4, res);
            }
            o->f4->SetVisible(func_02031d88, 0);
            o->f4->SetColor(func_02031e20, 0);
            o->f4->f2f = 0;
            o->f18 = data_020ec77c;
            o->fc.x = 0;
            o->fc.y = 0;
            o->fc.z = 0;
            if (CurEvent()->type == 4) {
                Vec_02030384 v;
                SetVec((s32 *)&v, 0x24e000);
                o->f3c = v;
            } else {
                Vec_02030384 v;
                SetVec((s32 *)&v, 0x258000);
                o->f3c = v;
            }
            o->f4->SetTransform(&o->fc, &o->f18, &o->f3c);
        } else {
            o->f4 = 0;
        }
    }
    {
        Config_02030384 *cfg = data_027e0064;
        if (!cfg->fbd2) {
            func_0200f2e4(data_027e0060, Hash(data_02106d6c), Hash(data_02106d74), 0, cfg->fb90);
        }
    }
    if (CurEvent()->f24) {
        s32 j;
        for (j = 0; j < o->f774; j++) {
            func_0202dcf4(data_027e0074[j]);
        }
    }
    {
        Vec_02030384 dir;
        data_02115114->fe = 0x3e34;
        dir.x = 0x1000;
        dir.y = -0x1000;
        dir.z = 0;
        func_02039444(data_02115114, &dir, 0x7fff);
    }
    if (found != NULL) {
        func_020260b4(found);
    }
    func_02033a64(data_027e0070);
    if (o->f77c == 1) {
        if (o->f784) {
        CamSt_02030384 *st;
        func_020103c4(o->f48, 1, 0);
        st = o->f48->f4;
        st->f9 = 1;
        st->f10 = 0;
        st->f18 = 0;
        st->f1c = -1;
        func_020104d0(o->f48);
        func_02007960(data_027e006c->f4c, 0);
        func_020075b4(data_027e006c->f4c);
        } else {
            func_020103c4(o->f48, 0, 0);
        }
    } else {
        func_020103c4(o->f48, 0, 0);
    }
    o->f788 = 0x1e;
    {
        Event_02030384 *ev = CurEvent();
        if (((ev->type == 1 && ev->f1c != 2) || ev->type == 7) && !data_027e0064->fbd2) {
            data_02114ec4 = New(0x1dc, func_0203b9e0);
            func_02039b7c(data_027e0188, data_02114ec4, 2);
        }
    }
    o->f60->Start();
    func_0204276c(func_02043154(data_027e018c), 0, func_02032050);
    func_02042760(func_02043154(data_027e018c), 0, func_02032088);
    if (IsMode2() || func_02042f34(data_027e018c)) {
        func_0205f040(data_02118ba8, data_027e0070->f50);
        func_0205e478()->v1c(1);
    } else {
        switch (func_02042fb8(data_027e018c)) {
        case 0:
            func_02033c4c(data_027e0070);
            break;
        case 1:
        case 2:
            break;
        case 3:
            func_0205e478()->v18(data_027e0070->f50);
            func_0205e478()->v1a(0x46);
            break;
        }
    }
    if (func_02042fb8(data_027e018c) && o->f77c == 0) {
        o->f79c = *(u32 *)0x02fffc3c;
    }
    if (!IsMode2() && !func_02042f34(data_027e018c)) {
        func_020071c4(data_027e006c->f4c);
        func_0200780c(data_027e006c->f4c);
    }
}

#pragma thumb reset
