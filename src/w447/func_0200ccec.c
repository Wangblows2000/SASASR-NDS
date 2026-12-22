#include <nitro/types.h>

typedef struct { u32 v; } Hash_0200ccec;

typedef struct Rect_0200ccec {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
} Rect_0200ccec;

typedef struct Ent_0200ccec {
    u8 pad[0x1c];
    s32 f1c;
    u8 pad20[8];
} Ent_0200ccec;

typedef struct Lst_0200ccec {
    s32 idx;
    u8 pad4[8];
    Ent_0200ccec *ents;
} Lst_0200ccec;

typedef struct Mgr_0200ccec {
    void *cur;
    s32 x;
    s32 y;
    fx32 w;
    fx32 h;
    s32 f14;
    u8 pad18[4];
    s32 n;
    u8 pad20[4];
    void **list;
} Mgr_0200ccec;

typedef struct Sub_0200ccec {
    u32 f0;
    s32 kind;
    u8 pad[0xc];
} Sub_0200ccec;

typedef struct Self_0200ccec {
    void *vtbl;
    u8 pad4[3];
    u8 f7;
    Rect_0200ccec r;
    u8 pad1c[0x14];
    void *f30;
    u8 pad34[4];
    Sub_0200ccec sub;
    s32 f4c;
} Self_0200ccec;

extern u8 data_02103a38[];
extern u8 data_02114f5d;
extern Lst_0200ccec *data_027e0094;
extern char data_02103a64[];
extern char data_02103a7c[];
extern char data_02103a84[];
extern char data_02103a98[];
extern void *data_021145cc;
extern Mgr_0200ccec *data_02114600;

void func_0200d278(Sub_0200ccec *s);
void func_0200d298(Sub_0200ccec *s, s32 a, s32 b, const char *name);
s32 func_020d680c(char *dst, const char *fmt, ...);
u32 func_0203b000(Hash_0200ccec *h, const char *s);
void func_02005810(void *ctx, Hash_0200ccec h, const char *s);
Rect_0200ccec *func_02005b18(void *ctx, Hash_0200ccec a, Hash_0200ccec b);
void func_02005c60(void *ctx, Hash_0200ccec a, Hash_0200ccec b);
void func_02005aac(void *ctx, Hash_0200ccec a);
void *func_02038328(u32 size);
void *func_02006a2c(void *p, s32 a, s32 b, s32 c, s32 d, s32 e);

#pragma thumb on

static inline Hash_0200ccec MkHash_0200ccec(const char *s)
{
    Hash_0200ccec h;
    h.v = func_0203b000(&h, s);
    return h;
}

static inline void SetMgr_0200ccec(Mgr_0200ccec *g, s32 x, s32 y, fx32 w, fx32 h, s32 f14)
{
    g->x = x;
    g->y = y;
    g->w = w;
    g->h = h;
    g->f14 = f14;
}

#define FXC_0200ccec(x) ((fx32)((x) > 0 ? (x) * 4096 + 0.5f : (x) * 4096 - 0.5f))

Self_0200ccec *func_0200ccec(Self_0200ccec *self, s32 a, u8 b)
{
    Rect_0200ccec *r;
    void *p;
    s32 hgt;
    fx32 fh;
    fx32 fw;

    self->vtbl = data_02103a38;
    func_0200d278(&self->sub);
    self->f4c = 0;
    self->f7 = b;
    {
    char buf[0x40] = {0};
    data_02114f5d = 1;
    {
        s32 v = *(volatile s32 *)&data_027e0094->ents[data_027e0094->idx].f1c;
        func_020d680c(buf, data_02103a64, a, v);
    }
    func_02005810(data_021145cc, MkHash_0200ccec(data_02103a7c), buf);
    r = func_02005b18(data_021145cc, MkHash_0200ccec(data_02103a7c), MkHash_0200ccec(data_02103a84));
    if (r) {
        self->r.a = r->a;
        self->r.b = r->b;
        self->r.c = r->c;
        self->r.d = r->d;
        self->r.e = r->e;
    }
    func_02005c60(data_021145cc, MkHash_0200ccec(data_02103a7c), MkHash_0200ccec(data_02103a84));
    func_02005aac(data_021145cc, MkHash_0200ccec(data_02103a7c));
    data_02114f5d = 0;
    }
    p = func_02038328(0x28);
    if (p) {
        p = func_02006a2c(p, a, 2, 0x100, 0x100, 0x1000);
    }
    self->f30 = p;
    hgt = self->r.e;
    fh = FXC_0200ccec(self->r.d);
    fw = FXC_0200ccec(self->r.c);
    SetMgr_0200ccec(data_02114600, self->r.a, self->r.b, fw, fh, hgt);
    func_0200d298(&self->sub, 7, 0, data_02103a98);
    {
        Mgr_0200ccec *g = data_02114600;
        if (self->sub.kind == 1) {
            g->cur = &self->sub;
        } else {
            g->list[(u32)(++g->n - 1)] = &self->sub;
        }
    }
    return self;
}

#pragma thumb reset
