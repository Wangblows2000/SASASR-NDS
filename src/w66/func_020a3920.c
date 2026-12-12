#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 a;
    s32 b;
} Pair_020a3920;

typedef struct {
    u8 b0;
    u8 pad1[0x100 - 1];
    s32 f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    u8 pad110[0x1a4 - 0x110];
    s32 f1a4;
    Pair_020a3920 tab[9];
    u8 pad1f0[0x5b8 - 0x1f0];
    s32 f5b8;
    u8 pad5bc[4];
    s32 f5c0;
    u8 pad5c4[0x608 - 0x5c4];
    s32 f608;
    s32 f60c;
    u8 pad610[0x634 - 0x610];
} Obj_020a3920;

void *func_0209c67c(u32 size);
void func_0209c69c(void *p);
void func_020e12e0(void *dst, s32 c, u32 n);
BOOL func_020a9b7c(Obj_020a3920 **p);
int func_020a3a3c(Obj_020a3920 **p);
void func_020a3a00(Obj_020a3920 **p);
void func_0209c190(void);
u32 func_0209c198(void);
void func_020e2b5c(u32 seed);

int func_020a3920(Obj_020a3920 **out, s32 a1, s32 a2, s32 a3) {
    Obj_020a3920 *o;
    int rc;
    int i;
    *out = 0;
    o = func_0209c67c(sizeof(Obj_020a3920));
    if (o == 0)
        return 1;
    func_020e12e0(o, 0, sizeof(Obj_020a3920));
    o->b0 = 0;
    o->f5b8 = 0;
    o->f100 = 1;
    o->f104 = 0;
    o->f108 = 0;
    o->f10c = 0;
    o->f608 = a1;
    o->f60c = a2;
    o->f1a4 = a3;
    if (func_020a9b7c(&o) == 0) {
        func_0209c69c(o);
        return 1;
    }
    o->f5c0 = 0;
    for (i = 0; i < 9; i++) {
        o->tab[i].a = 0;
        o->tab[i].b = 0;
    }
    rc = func_020a3a3c(&o);
    if (rc != 0) {
        func_020a3a00(&o);
        return rc;
    }
    func_0209c190();
    func_020e2b5c(func_0209c198());
    *out = o;
    return 0;
}

#pragma thumb reset
