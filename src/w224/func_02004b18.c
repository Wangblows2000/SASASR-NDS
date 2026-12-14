#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fc;
} Sub_02004b18;

typedef struct {
    s32 f0;
    s32 id;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 active;
    Sub_02004b18 sub;
} Chan_02004b18;

typedef struct {
    void *h;
    Chan_02004b18 a;
    Chan_02004b18 b;
    u8 f64;
    u8 pad65[0x98 - 0x65];
    u8 f98;
    u8 pad99[0xa8 - 0x99];
    s32 fa8;
    s32 fac;
} Obj_02004b18;

void func_02039a00(void *, Sub_02004b18 *);
void func_020399f0(void *, Sub_02004b18 *);
void func_020d5208(void *, void *, u32);
s32 func_020ce1a4(s32, s32);

#pragma thumb on

void func_02004b18(Obj_02004b18 *o, s32 id, s32 p2, s32 p3, s32 p4, s32 p5)
{

    if (o->f64 != 0 && o->b.id == id) {
        return;
    }
    if (o->f64 == 0 && o->a.id == id) {
        return;
    }
    if (o->f64 != 0) {
        if (o->b.active && o->b.id != 0) {
            func_02039a00(o->h, &o->b.sub);
            o->b.active = 0;
        }
        if (o->a.id != 0) {
            func_02039a00(o->h, &o->a.sub);
            o->a.active = 0;
        }
        func_020d5208(&o->b, &o->a, 0x20);
        o->f64 = 0;
        if (o->a.id != 0) {
            o->a.sub.f0 = 0;
            o->a.sub.f4 = 0x1000;
            o->a.sub.f8 = o->a.id;
            o->a.sub.fc = 1;
            func_020399f0(o->h, &o->a.sub);
            o->a.active = 1;
        }
        o->a.sub.f4 = 0x1000;
    }
    o->f64 = 1;
    o->fa8 = 0;
    o->fac = p4;
    o->b.f8 = p5;
    o->b.f0 = 0;
    o->b.f10 = 0;
    o->b.id = id;
    o->b.fc = p2;
    o->b.f14 = func_020ce1a4(0x800, p3);
    o->b.f18 = p3;
    o->b.active = 0;
    o->f98 = 0;
}

#pragma thumb reset
