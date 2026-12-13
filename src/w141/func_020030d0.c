#include <nitro/types.h>

typedef struct { s32 v; } Key_020030d0;

typedef struct {
    u8 pad0[8];
    s32 n;
    u8 tab[1];
} Res_020030d0;

typedef struct {
    void *vt;
    s32 f4;
    s32 f8;
    Res_020030d0 *fc;
    Key_020030d0 f10;
    Key_020030d0 f14;
    u8 f18;
    s32 f1c;
    u8 *f20;
    s32 f24;
    u8 *f28;
    s32 f2c;
    u8 *f30;
    s32 f34;
} Obj_020030d0;

extern void *data_021145c4;
extern void *data_021145cc;
extern void *data_021030e8[];

Obj_020030d0 *func_02005138(void *, Key_020030d0);
void *func_02038328(u32);
Res_020030d0 *func_02005b18(void *, Key_020030d0, Key_020030d0);
s32 func_02005e0c(void *, Key_020030d0, Key_020030d0);
void func_020050b4(void *, Obj_020030d0 *);

#pragma thumb on

static inline void Ctor_020030d0(Obj_020030d0 *p, Key_020030d0 id)
{
    p->f4 = id.v;
    p->f8 = 0;
    p->vt = data_021030e8;
    p->f10.v = -1;
    p->f14.v = -1;
}

Obj_020030d0 *func_020030d0(Key_020030d0 a, Key_020030d0 b, Key_020030d0 id, BOOL flag)
{
    Obj_020030d0 *p;
    Res_020030d0 *r;

    if (id.v == -1) {
        id.v = a.v + b.v;
    }
    p = func_02005138(data_021145c4, id);
    if (p != NULL) {
        return p;
    }
    p = func_02038328(sizeof(Obj_020030d0));
    if (p != NULL) {
        Ctor_020030d0(p, id);
    }
    p->f10 = a;
    p->f14 = b;
    p->f18 = (flag == FALSE);
    if (flag) {
        r = func_02005b18(data_021145cc, a, b);
        p->fc = r;
        p->f1c = -1;
        p->f20 = r->tab + r->n * 0x48;
        p->f24 = *(s32 *)p->f20;
        p->f20 += 4;
        p->f28 = (u8 *)(((u32)p->f20 + p->f24 + 3) & ~3);
        p->f2c = *(s32 *)p->f28;
        p->f28 += 4;
        p->f30 = p->f28 + p->f2c * 4;
        p->f34 = *(s32 *)p->f30;
        p->f30 += 4;
    } else {
        p->fc = NULL;
        p->f1c = func_02005e0c(data_021145cc, a, b);
    }
    func_020050b4(data_021145c4, p);
    return p;
}

#pragma thumb reset
