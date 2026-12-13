#include <nitro/types.h>
#include <w1/handle.h>

typedef UnkStruct_Handle4 Hash_0203b414;
typedef struct { s32 x, y, z; } Vec_0203b414;
typedef struct { const char *n[7]; } Names_0203b414;

typedef struct {
    u8 pad0[0xd];
    u8 fd;
} Sub_0203b414;

typedef struct {
    u8 pad0[0x10];
    void *f10;
    Sub_0203b414 **f14;
    u8 pad18[0x2d - 0x18];
    u8 f2d;
} Model_0203b414;

typedef struct {
    u32 f0;
    Hash_0203b414 f4;
    const char *f8;
    void *fc;
    u32 f10;
    u32 f14;
} Desc_0203b414;

typedef struct {
    u8 pad0[0x34];
    Vec_0203b414 scale;
    Model_0203b414 *f40;
    u8 pad44[0x50 - 0x44];
    Hash_0203b414 f50;
    void *f54[1];
    void *f58;
    void *f5c;
    u8 pad60[0x70 - 0x60];
    void *f70[7];
    u8 pad8c[0x98 - 0x8c];
    u32 f98;
} Obj_0203b414;

extern s32 data_02115174[];
extern void *data_021145c4;
extern void *data_021145cc;
extern Names_0203b414 data_02107d3c;
extern char data_02107e3c[];
extern char data_02107e4c[];
extern char data_02107e5c[];
extern void *data_027e0188;

void func_0200ef1c(Obj_0203b414 *o, const Desc_0203b414 *d);
void func_020dac5c(char *dst, const char *src);
void *func_020383d0(Hash_0203b414 a, const char *name, u32 c, Hash_0203b414 d, u8 e, u8 f);
Model_0203b414 *func_02039478(void *p);
void func_020051b0(void *mgr, void *p);
void func_0200ef58(Obj_0203b414 *o);
void func_020e2a38(char *dst, const char *fmt, ...);
u32 func_0203b000(Hash_0203b414 *h, const char *s);
BOOL func_02005f1c(void *mgr, Hash_0203b414 a, Hash_0203b414 b);
void *func_020030d0(Hash_0203b414 a, Hash_0203b414 b, Hash_0203b414 c, s32 d);
void *func_02004fac(Hash_0203b414 a, Hash_0203b414 b, Hash_0203b414 c);
void func_02039598(Model_0203b414 *m);
void func_02004c2c(void *a, void *b, s32 c, s32 d);
void func_02039b7c(void *a, Model_0203b414 *m, u32 c);

static inline void SetV_0203b414(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline Hash_0203b414 NoneH(void) { Hash_0203b414 n; n.v = -1; return n; }
#pragma thumb on

BOOL func_0203b414(Obj_0203b414 *o, const Desc_0203b414 *d)
{
    char buf[0x100];
    Names_0203b414 names;
    Vec_0203b414 sv;
    s32 i;

    func_0200ef1c(o, d);
    {
        u32 k = d->f0;
        s32 s;
        o->f98 = k;
        s = data_02115174[k];
        SetV_0203b414((s32 *)&sv, s, s, s);
    }
    o->scale.x = sv.x;
    o->scale.y = sv.y;
    o->scale.z = sv.z;
    o->f50 = d->f4;
    func_020dac5c(buf, d->f8);
    if (d->fc == NULL) {
        Hash_0203b414 none;
        void *p;
        none.v = -1;
        p = func_020383d0(o->f50, buf, d->f10, none, 0, 0);
        o->f40 = func_02039478(p);
        if (p != NULL) {
            func_020051b0(data_021145c4, p);
        }
    } else {
        o->f40 = func_02039478(d->fc);
    }
    func_0200ef58(o);
    (*o->f40->f14)->fd = 1;
    o->f40->f2d = 0;
    names = data_02107d3c;
    for (i = 0; i < 7; i++) {
        Hash_0203b414 h;
        o->f54[i] = NULL;
        func_020e2a38(buf, data_02107e3c, names.n[i]);
        h.v = func_0203b000(&h, buf);
        if (func_02005f1c(data_021145cc, o->f50, h)) {
            Hash_0203b414 h2;
            Hash_0203b414 none;
            h2.v = func_0203b000(&h2, buf);
            none.v = -1;
            o->f54[i] = func_020030d0(o->f50, h2, none, 1);
        }
    }
    if (o->f5c == NULL) {
        Hash_0203b414 h;
        h.v = func_0203b000(&h, data_02107e4c);
        if (func_02005f1c(data_021145cc, o->f50, h)) {
            Hash_0203b414 h2;
            Hash_0203b414 none = NoneH();
            h2.v = func_0203b000(&h2, data_02107e4c);
            o->f5c = func_020030d0(o->f50, h2, none, 1);
        }
    }
    func_02039598(o->f40);
    if (o->f5c != NULL) {
        func_02004c2c(o->f40->f10, o->f5c, 0x1000, 0);
    } else if (o->f58 != NULL) {
        func_02004c2c(o->f40->f10, o->f58, 0x1000, 0);
    } else {
        func_02004c2c(o->f40->f10, o->f54[0], 0x1000, 0);
    }
    for (i = 0; i < 7; i++) {
        Hash_0203b414 h;
        o->f70[i] = NULL;
        func_020e2a38(buf, data_02107e5c, names.n[i]);
        h.v = func_0203b000(&h, buf);
        if (func_02005f1c(data_021145cc, o->f50, h)) {
            Hash_0203b414 h2;
            Hash_0203b414 none;
            h2.v = func_0203b000(&h2, buf);
            none.v = -1;
            o->f70[i] = func_02004fac(o->f50, h2, none);
        }
    }
    func_02039b7c(data_027e0188, o->f40, d->f14);
    return TRUE;
}

#pragma thumb reset
