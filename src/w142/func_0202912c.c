#include <nitro/types.h>

typedef struct { u32 v; } Hash_0202912c;

typedef struct {
    const char *name;
    u8 pad4[0x14];
} Ent_0202912c;

typedef struct {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x14 - 0xf];
    void **f14;
    u8 pad18[0x20 - 0x18];
    void *f20;
    void *f24;
    void *f28;
    u8 pad2c;
    u8 f2d;
    u8 pad2e[0x7c - 0x2e];
    void *f7c;
    void *f80;
} Mdl_0202912c;

typedef struct {
    u8 pad0[4];
    u8 f4[0xc];
    u8 f10[0x24];
    u8 f34[0x83c - 0x34];
    s32 f83c;
    u8 pad840[0xc4c - 0x840];
    Mdl_0202912c *fc4c;
    u8 padc50[2];
    u8 fc52;
} Obj_0202912c;

typedef struct {
    u8 f0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
} Tex_0202912c;

extern Ent_0202912c data_02106130[];
extern char data_0210638c[];
extern char data_02106748[];
extern char data_0210675c[];
extern void *data_021145c4;
extern void *data_021145cc;
extern void *data_027e0188;
extern u8 data_02114f5d;
extern Tex_0202912c data_02114d84;

void func_02037fe0(s32 a);
void func_02037ff8(void);
u32 func_0203b000(Hash_0202912c *h, const char *s);
void *func_020383d0(Hash_0202912c a, const char *b, u32 c, Hash_0202912c d, u8 e, u8 f);
Mdl_0202912c *func_02039478(void *p);
void func_020051b0(void *mgr, void *p);
void func_02039598(Mdl_0202912c *p);
void func_02039b7c(void *a, Mdl_0202912c *p, u32 b);
void *func_02005bbc(void *mgr, Hash_0202912c a, Hash_0202912c b);
void *func_02005b18(void *mgr, Hash_0202912c a, Hash_0202912c b);
u32 func_02005e0c(void *mgr, Hash_0202912c a, Hash_0202912c b);
u32 func_02005e6c(void *mgr, Hash_0202912c a, Hash_0202912c b);
void func_02005c60(void *mgr, Hash_0202912c a, Hash_0202912c b);
void func_020d752c(void *p, u32 size);
void func_0203abd8(void *p, u32 a, u32 b);
void func_02038944(void *o, void *ents, u32 size, u8 alloc, s32 count, void **handles);
void func_0203830c(void);
void func_0202be68(void);
void func_0202b8ac(void);

#pragma thumb on

static inline Hash_0202912c MkHash_0202912c(const char *s)
{
    Hash_0202912c h;
    h.v = func_0203b000(&h, s);
    return h;
}

static inline void SetBufs_0202912c(Mdl_0202912c *m, void *a, void *b, void *c)
{
    m->f20 = a;
    m->f24 = b;
    m->f28 = c;
}

static inline void SetCb_0202912c(Mdl_0202912c *m, void *f, void *arg)
{
    m->f7c = f;
    m->f80 = arg;
}

static inline Hash_0202912c NoneH_0202912c(void)
{
    Hash_0202912c h;
    h.v = -1;
    return h;
}

void func_0202912c(Obj_0202912c *o)
{
    void *tex;
    void *res;
    void *ents;
    u32 size;

    func_02037fe0(1);
    res = func_020383d0(MkHash_0202912c(data_02106130[o->f83c].name), data_0210638c, 0, NoneH_0202912c(), 0, 1);
    o->fc4c = func_02039478(res);
    if (res != 0) {
        func_020051b0(data_021145c4, res);
    }
    func_02039598(o->fc4c);
    o->fc4c->fe = 2;
    o->fc4c->f2d = 0;
    SetBufs_0202912c(o->fc4c, o->f4, o->f10, o->f34);
    if (o->f83c == 0xd) {
        SetCb_0202912c(o->fc4c, (void *)func_0202be68, o);
    } else if (o->f83c == 2 || o->f83c == 10 || o->f83c == 5 || o->f83c == 12) {
        SetCb_0202912c(o->fc4c, (void *)func_0202b8ac, o);
    }
    func_02037ff8();
    func_02039b7c(data_027e0188, o->fc4c, 1);
    data_02114f5d = 1;
    tex = func_02005bbc(data_021145cc, MkHash_0202912c(data_02106130[o->f83c].name), MkHash_0202912c(data_02106748));
    ents = func_02005b18(data_021145cc, MkHash_0202912c(data_02106130[o->f83c].name), MkHash_0202912c(data_0210675c));
    size = func_02005e0c(data_021145cc, MkHash_0202912c(data_02106130[o->f83c].name), MkHash_0202912c(data_0210675c));
    func_020d752c(tex, func_02005e6c(data_021145cc, MkHash_0202912c(data_02106130[o->f83c].name), MkHash_0202912c(data_02106748)));
    func_0203abd8(tex, data_02114d84.f8, data_02114d84.f4);
    func_02038944(*o->fc4c->f14, ents, size, 0, 1, &tex);
    func_02005c60(data_021145cc, MkHash_0202912c(data_02106130[o->f83c].name), MkHash_0202912c(data_0210675c));
    func_02005c60(data_021145cc, MkHash_0202912c(data_02106130[o->f83c].name), MkHash_0202912c(data_02106748));
    data_02114f5d = 0;
    func_0203830c();
    data_02114d84.f0 = 1;
    o->fc52 = 1;
}

#pragma thumb reset
