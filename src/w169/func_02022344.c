// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

typedef struct {
    s32 n;
} List_02022344;

struct Game_02022344 {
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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void Draw();
    virtual void v1c();
    virtual void v1d();
    virtual void Update();
    virtual void Finish();
    u32 f4;
    u8 *f8;
    List_02022344 fc;
    u8 pad10[0x20c - 0x10];
    s32 f20c;
    u8 pad210[0x213 - 0x210];
    u8 f213;
};

typedef struct {
    u8 pad0[4];
    fx32 f4;
    fx32 f8;
    u8 padc[0x18 - 0xc];
    fx32 f18;
    u8 pad1c[0x20 - 0x1c];
    fx32 f20;
    fx32 f24;
    u8 pad28[0x2c - 0x28];
    fx32 f2c;
} Param_02022344;

extern "C" void func_020208e0(void *p, s32 a, s32 b, s32 c);
struct Gauge_02022344 {
    u8 pad0[0x1c];
    s32 max;
    void Set(s32 a, s32 b, s32 c) { func_020208e0(this, a, b, c); }
};

typedef struct {
    u8 pad0[0x7b4];
    Gauge_02022344 gauge;
} Racer_02022344;

#define F32_02022344(p, o) (*(s32 *)((p) + (o)))

extern "C" {
extern u8 *data_027e006c;
extern void *data_021145fc;
extern Param_02022344 data_02104fa8;
s32 func_02021420(Game_02022344 *o);
fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cd8e8(fx32 a, fx32 b);
void func_02020900(void *p, s32 a, s32 b);
void func_020208e0(void *p, s32 a, s32 b, s32 c);
void func_0200c44c(void *p, s32 a);
void func_0205e118(u32 id, s32 a, s32 b);
void func_02021150(List_02022344 *l);
void func_020215d0(Game_02022344 *o, s32 a);
void func_0202156c(Game_02022344 *o);
void func_02030c44(void *p, s32 a);
void func_02007898(void *p);
BOOL func_02031f90(void *p);
void func_0200c688(void *p, u8 *q, s32 a);
void func_0200c778(void *p);
void func_02021550(Game_02022344 *o);
void func_020214b0(Game_02022344 *o);
void func_02022344(Game_02022344 *o);
}

#pragma thumb on
static inline void SetGauge_02022344(u8 *r, s32 v) { func_020208e0(r + 0x7b4, 6, v, 1); }

void func_02022344(Game_02022344 *o)
{
    s32 r;
    u8 f;
    fx32 v;
    fx32 s;
    fx32 t;
    s32 x;

    r = func_02021420(o);
    f = o->f213;
    o->f213 = 0;
    if (o->f8[0x85a]) {
        if (o->f20c >= 0) {
            v = F32_02022344(o->f8, 0x8cc);
            s = F32_02022344(o->f8, 0x6e8);
            if (v < 0) {
                v = -v;
            }
            t = func_020cd8e8(func_020ce1a4(v, data_02104fa8.f18), s);
            if (t > data_02104fa8.f24) {
                t = 0x1000;
            }
            x = func_020ce1a4(func_020ce1a4(func_020ce1a4(func_020ce1a4(func_020ce1a4(F32_02022344(o->f8, 0x8c4), data_02104fa8.f8), data_02104fa8.f20), t), data_02104fa8.f2c), data_02104fa8.f4) >> 12;
            o->f20c += x;
            func_02020900(o->f8 + 0x7b4, 6, x);
            if (r > 0) {
                f = 1;
            }
            if (!f && o->f8[0x120]) {
                func_0200c44c(data_021145fc, 1);
            }
        }
    } else {
        o->f20c = 0;
    }
    if (f) {
        if (o->f20c > 0) {
            func_0205e118(0x330c48b6, 0, 0);
        }
        { s32 m = *(volatile s32 *)(o->f8 + 0x7d0) - o->f20c; func_020208e0(o->f8 + 0x7b4, 6, m, 1); }
        o->f20c = -1;
    }
    if (!o->f8[0xacc]) {
        func_02021150(&o->fc);
    }
    func_020215d0(o, 1);
    if (o->f8[0xacc]) {
        o->Finish();
        func_0202156c(o);
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
    }
    o->Update();
    if (o->f8[0xacc]) {
        if (func_02031f90(data_027e006c)) {
            func_0200c688(*(void **)(data_027e006c + 0x5c), o->f8, 1);
            func_0200c778(*(void **)(data_027e006c + 0x5c));
        } else {
            func_0200c688(*(void **)(data_027e006c + 0x5c), o->f8, 0);
            func_02021550(o);
            func_020214b0(o);
        }
    }
    o->Draw();
}
#pragma thumb reset
