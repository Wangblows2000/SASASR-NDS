// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

struct UnkHash_020264ac {
    u32 v;
    UnkHash_020264ac &operator=(u32 x) { v = x; return *this; }
};

struct UnkObj_020264ac {
    virtual void v0();
    virtual void v1();
};

typedef struct {
    u8 pad0[0x44];
    UnkStruct_Handle4 f44;
} UnkRes_020264ac;

typedef struct {
    const char *name;
    u8 pad4[0x18 - 4];
} UnkEntry_020264ac;

typedef struct {
    u8 f0;
    u8 pad1[3];
    void *f4;
    void *f8;
} UnkCfg_020264ac;

struct UnkStruct_020264ac {
    void *vtbl;
    u8 pad4[0x40 - 4];
    UnkObj_020264ac *f40;
    u8 pad44[0x69c - 0x44];
    s32 f69c;
    UnkObj_020264ac *f6a0;
    UnkObj_020264ac *f6a4;
    u8 pad6a8[0x764 - 0x6a8];
    void *f764;
    UnkObj_020264ac *f768;
    UnkRes_020264ac *f76c;
    UnkRes_020264ac *f770;
    UnkRes_020264ac *f774[2];
    u8 pad77c[0x79c - 0x77c];
    UnkRes_020264ac *f79c;
    UnkRes_020264ac *f7a0;
    u8 pad7a4[0x7a8 - 0x7a4];
    UnkRes_020264ac *f7a8;
    UnkRes_020264ac *f7ac;
    UnkRes_020264ac *f7b0;
    u8 pad7b4[0x7e8 - 0x7b4];
    u8 f7e8[0x83c - 0x7e8];
    s32 f83c;
    u8 pad840[0xb64 - 0x840];
    s32 fb64;
    s32 fb68;
    u8 padb6c[0xb78 - 0xb6c];
    s32 fb78;
    u8 padb7c[0xbdc - 0xb7c];
    UnkObj_020264ac *fbdc[2];
    u8 padbe4[0xc28 - 0xbe4];
    void *fc28[2];
    void *fc30[2];
    s32 fc38;
    u8 padc3c[0xc4c - 0xc3c];
    UnkObj_020264ac *fc4c;
    u8 padc50[2];
    u8 fc52;
};

extern "C" {

extern u8 data_021060f4[];
extern void *data_02114600;
extern void *data_021145c4;
extern void *data_021145cc;
extern void *data_027e0060;
extern u8 *data_027e0064;
extern UnkEntry_020264ac data_02106130[];
extern char data_02106334[];
extern UnkCfg_020264ac data_02114d84;
extern void (*data_021139a0)(void *);
extern void (*data_021139a8)(void *);

void func_0200ccac(void *list, void *item);
void func_020051b0(void *, void *);
void func_0200d284(void *);
void func_02038344(void *);
void func_0202e3b8(void *);
void func_0200f23c(void *s, UnkStruct_Handle4 key);
u32 func_0203b000(UnkHash_020264ac *h, const char *s);
void func_02005aac(void *, UnkHash_020264ac);
void func_0205e194(s32 h);
void func_0200ef00(UnkStruct_020264ac *);

static inline void Release_020264ac(UnkRes_020264ac *r)
{
    UnkStruct_Handle4 k;
    k.v = r->f44.v;
    func_0200f23c(data_027e0060, k);
}

static inline void Unload_020264ac(const char *name)
{
    UnkHash_020264ac h;
    h = func_0203b000(&h, name);
    func_02005aac(data_021145cc, h);
}

static inline void Del_020264ac(UnkObj_020264ac *p) { if (p) p->v1(); }
static inline void Rel_020264ac(void *p) { if (p) func_020051b0(data_021145c4, p); }
static inline void Free_020264ac(void *p) { if (p != NULL) { func_0200d284(p); func_02038344(p); } }
UnkStruct_020264ac *func_020264ac(UnkStruct_020264ac *o)
{
    s32 i;

    o->vtbl = data_021060f4;
    if (data_02114600 != NULL)
        func_0200ccac(data_02114600, o->f7e8);
    if (o->f40 != 0)
        o->f40->v1();
    o->f40 = 0;
    if (o->fc4c != 0)
        o->fc4c->v1();
    o->fc4c = 0;
    for (i = 0; i < 2; i++) {
        Del_020264ac(o->fbdc[i]);
        Rel_020264ac(*(void * volatile *)&o->fc30[i]);
        o->fc30[i] = NULL;
        Free_020264ac(o->fc28[i]);
    }
    {
        void *p = o->f764;
        if (p != NULL) {
            func_0202e3b8(p);
            func_02038344(p);
        }
    }
    if (o->f76c != NULL)
        Release_020264ac(o->f76c);
    Unload_020264ac(data_02106130[o->f83c].name);
    if (o->fbdc[0] != 0 && o->fc38 != o->f83c) {
        Unload_020264ac(data_02106130[o->fc38].name);
    }
    o->fbdc[0] = 0;
    o->fbdc[1] = 0;
    if (o->f768 != 0)
        o->f768->v1();
    o->fb78 = 0;
    func_0205e194(o->fb68);
    func_0205e194(o->fb64);
    func_0205e194(0xa706b025);
    func_0205e194(0xf6d448f4);
    func_0205e194(0x9e664b64);
    if (o->f6a0 != 0)
        o->f6a0->v1();
    if (o->f6a4 != 0)
        o->f6a4->v1();
    Release_020264ac(o->f770);
    Release_020264ac(o->f79c);
    Release_020264ac(o->f7a0);
    Unload_020264ac(data_02106334);
    if (o->f7a8 != NULL)
        Release_020264ac(o->f7a8);
    if (o->f7ac != NULL)
        Release_020264ac(o->f7ac);
    if (o->f7b0 != NULL)
        Release_020264ac(o->f7b0);
    for (i = 0; i < 2; i++) {
        if (o->f774[i] != NULL)
            Release_020264ac(o->f774[i]);
    }
    if (o->fc52)
        data_02114d84.f0 = 0;
    if (o->f69c == 0 && data_027e0064[0xbcd] == 0) {
        data_021139a0(data_02114d84.f8);
        data_021139a8(data_02114d84.f4);
        data_02114d84.f8 = NULL;
        data_02114d84.f4 = NULL;
    }
    func_0200d284(o->f7e8);
    func_0200ef00(o);
    func_02038344(o);
    return o;
}

}

#pragma thumb reset
