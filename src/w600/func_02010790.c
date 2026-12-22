// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct F;

extern "C" {
void func_020114e0(F *, const char *);
void func_0200fdec(F *, s32);
void func_0200fdf8(F *, s32);
void func_0200ff84(F *, const F *);
}

struct F {
    s32 v;
    F() {}
    F(const F &o) { func_0200ff84(this, &o); }
    F(const char *s) { func_020114e0(this, s); }
    F(int n) { func_0200fdf8(this, n); }
    F(s32 n, int) { func_0200fdec(this, n); }
};
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[9]; } M;
typedef struct { s32 w[6]; } V2;
typedef struct { F a, b; } F2;
typedef struct { F f[10]; } Ent;

typedef struct {
    u8 pad0[4];
    void *obj;
    V2 body8;
    V2 body20;
    F2 s38;
    F2 s40;
    F2 s48;
    F2 s50;
    F2 s58;
    struct { s32 lo, hi; } range[8];
    s32 nRange;
    F fa4;
    F fa8;
    s32 cntac;
    u8 flagb0;
} Cam;

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual F v4();
};

extern "C" {

extern char data_021040cc[];
extern s32 data_02104004;
extern s32 data_02103ff4;
extern s32 data_02104058;
extern Ent data_0211466c[];
extern s32 data_020ec308;
extern s32 data_020ec30c;
extern s32 data_020ec310;
extern F data_02104054;
extern F data_02104050;
extern s32 data_0210404c;
extern s32 data_02104048;
extern s32 data_02104044;
extern F data_02104040;
extern F data_02104000;
extern u32 data_02114668;
extern F data_02114664;
extern s32 data_02104060;
extern s32 data_02104064;
extern F data_02104038;
extern F data_02104034;

void *func_020114c8(void *);
void *func_020114cc(void *);
s32 func_020114d0(const F &, const F &);
V *func_02011524(void *);
void func_02011528(V *, const V *, const s32 &);
void func_020114f0(V *, const V *, const V *);
V *func_02011580(void *);
V *func_02011584(void *);
void func_0201032c(V *, const V *);
s32 func_02011588(void *);
s32 func_02011594(void *);
M *func_020115b8(void *);
M *func_020115bc(void *);
void func_0201159c(M *, const M *);
void func_02010774(V *, const V *);
void func_020104dc(V *, s32);
void func_02010758(V2 *, const V *, const V *);
void func_020118b4(V2 *, const V2 *);
void func_020115c8(F *, s32);
void func_0200fdf4(F *);
s32 func_020115cc(void *);
s32 func_020115e0(void *);
F func_020103a0(const F &, const s32 &);
F func_020115f0(void *);
F func_0201031c(const F &, const F &);
void func_020102a4(F *, const F &);
V *func_020115fc(V *);
F func_02011600(const F &);
s32 func_020102fc(const F &);
F func_02011648(const F &);
void func_020cc738(M *, V *, s32, s32);
V *func_02011698(V *);
void func_020ccd04(V *, M *, V *);
s32 func_0201169c(void *);
void func_020118d0(V2 *, V *, const F &, const F &);
void func_02011a30(V *, const V2 *);
s32 func_020116a8(void *);
s32 func_020116bc(F *, F *);
void func_020116cc(F *, s32);
s32 func_020116d4(F *, F *);
void func_020116e4(F *, s32);
F func_020116ec(const F &);
void func_020102c4(V *, const V *);
void func_020104ac(F2 *, const F &, const F &);
s32 func_020116f4(void *);
void func_02010350(F2 *, const F &, const F &, const F &);
s32 func_020116fc(void *);
s32 func_02010294(F *, F *);
F func_02010388(const F &, const F &);
void func_020103b0(F *, const F &);
void func_02010310(F *, const F &);
F func_02010348(const F2 &);
void func_0200fdf0(V *);
s32 func_02011710(void *);
s32 func_0201171c(void *);
V *func_0201173c(void *);
void func_02011740(F *, s32);
s32 func_02011748(void *);
V *func_020117a0(void *);
s32 func_0201177c(V *);
void func_020117b4(V *, V *);
s32 func_020117a8(V *, V *);
u16 func_020ce1dc(s32);
u64 _ull_mul(u64, u64);
void func_02010300(F *, s32);
void func_020104ec(F *, s32);
s32 func_02011804(void *);
void func_02011810(V *, V *);
s32 func_0201176c(const F &, const F &);
void func_02011860(V *, void *);
void func_0201182c(V *, const V *, const V *);
V *func_020102ac(V *);
void func_02011a40(V2 *, V *, V *);
s32 func_02011638(s32);
s32 func_02011684(s32);
s32 func_02011870(V *);
s32 func_0201187c(void *);
s32 func_020118a0(void *);
s32 func_020118ac(void *);
F func_02010394(const F &, const F &);

}

static inline void Offset2(V *out, const V *pos, M *m, const s32 &y, const s32 &z,
                           V *L2c8, V *L2bc, V *L2b0, V *L2a4)
{
    func_02011528(L2b0, func_02011580(m), y);
    func_020114f0(L2bc, pos, L2b0);
    func_02011528(L2a4, func_02011584(m), z);
    func_020114f0(L2c8, L2bc, L2a4);
    func_0201032c(out, L2c8);
}
static inline void Offset3(V *out, const V *pos, M *m, const s32 &y, const s32 &z, const s32 &x,
                           V *L280, V *L274, V *L268, V *L25c, V *L250, V *L244, V *L238)
{
    func_02011528(L25c, func_02011580(m), y);
    func_020114f0(L268, pos, L25c);
    func_02011528(L250, func_02011584(m), z);
    func_020114f0(L274, L268, L250);
    func_02011528(L238, func_0201173c(m), data_020ec310);
    func_02011528(L244, L238, x);
    func_020114f0(L280, L274, L244);
    func_0201032c(out, L280);
}

extern "C" void func_02010790(Cam *cam, V *a1, V *a2, V *a3, F *a4)
{
    M L478;
    V L46c;
    V L460;
    M L43c;
    V L430;
    V L424;
    V L418;
    V L40c;
    M L3e8;
    V L3dc;
    M L3b8;
    V L3ac, L3a0, L394, L388, L37c, L370;
    V2 L358;
    V L34c, L340, L334, L328, L31c, L310, L304, L2f8, L2ec, L2e0, L2d4;
    V L2c8, L2bc, L2b0, L2a4, L298, L28c, L280, L274, L268, L25c, L250, L244, L238;
    V L22c, L220, L214, L208, L1fc, L1f0, L1e4, L1d8, L1cc, L1c0, L1b4, L1a8;
    V L19c, L190, L184, L178;
    F L174, L170, L16c, L168, L164, L160;
    void *p4;
    void *pm;
    Ent *e;
    BOOL found;
    BOOL flag;
    int i;
    V *pos;
    V *ax;
    s32 s, c;

    p4 = func_020114c8(cam->obj);
    pm = func_020114cc(p4);
    if (func_020114d0(((Obj *)p4)->v4(), F(data_021040cc))) {
        pos = func_02011524(p4);
        func_02011528(&L394, func_02011580(pm), data_02104004);
        func_020114f0(&L3a0, pos, &L394);
        func_02011528(&L388, func_02011584(pm), data_02103ff4);
        func_020114f0(&L3ac, &L3a0, &L388);
        func_0201032c(a1, &L3ac);
        func_0201032c(a3, func_02011584(pm));
        pos = func_02011524(p4);
        func_02011528(&L370, func_02011584(pm), data_02104058);
        func_020114f0(&L37c, pos, &L370);
        func_0201032c(a2, &L37c);
        return;
    }

    e = &data_0211466c[func_02011588(p4)];
    found = FALSE;
    for (i = 0; i < cam->nRange; i++) {
        if (func_02011594(p4) >= cam->range[i].lo && func_02011594(p4) <= cam->range[i].hi) {
            found = TRUE;
            break;
        }
    }
    { M *m = &L478; func_0201159c(m, found ? func_020115b8(p4) : func_020115bc(p4)); }
    func_02010774(&L46c, func_02011524(p4));

    if (cam->flagb0) {
        func_020104dc(&L340, 0);
        func_02010774(&L34c, func_02011584(&L478));
        func_02010758(&L358, &L34c, &L340);
        func_020118b4(&cam->body8, &L358);
        func_020115c8(&cam->fa8, -0x1000);
    } else {
        func_02010774(&L460, func_02011584(&L478));
        func_0200fdf4(&L174);
        if (func_02011588(p4) == 0xe && func_020115cc(p4)) {
            func_020102a4(&L174, func_020103a0(F(func_020115e0(p4), 0), data_020ec308));
        } else {
            func_020102a4(&L174, func_0201031c(func_020103a0(F(func_020115e0(p4), 0), data_020ec30c), func_020115f0(p4)));
        }
        ax = func_020115fc(func_02011580(&L478));
        s = func_020102fc(func_02011600(L174));
        c = func_020102fc(func_02011648(L174));
        func_020cc738(&L43c, ax, s, c);
        func_020ccd04(func_020115fc(&L460), &L43c, func_02011698(&L460));
        func_020118d0(&cam->body8, &L460, F(-func_0201169c(p4) ? 0x23d : 0xa4, 0), F(0x533, 0));
    }

    func_02011a30(&L334, &cam->body8);
    func_0201032c(a3, &L334);
    if (func_020116a8(p4)) {
        if (func_020116bc(&cam->fa4, &data_02104054))
            func_020116cc(&cam->fa4, 0x400);
    } else {
        if (func_020116d4(&cam->fa4, &data_02104050))
            func_020116e4(&cam->fa4, 0x400);
    }

    if (func_0201169c(p4)) {
        func_02011528(&L310, func_02011580(pm), func_020102fc(func_020116ec(e->f[5])));
        func_02011528(&L31c, &L310, data_0210404c);
        func_020114f0(&L328, &L46c, &L31c);
        func_0201032c(a2, &L328);
        func_02011528(&L2f8, func_02011584(pm), func_020102fc(e->f[4]));
        func_02011528(&L304, &L2f8, data_02104048);
        func_020102c4(a2, &L304);
    } else {
        func_02011528(&L2e0, func_02011580(pm), func_020102fc(e->f[5]));
        func_020114f0(&L2ec, &L46c, &L2e0);
        func_0201032c(a2, &L2ec);
        func_02011528(&L2d4, func_02011584(pm), func_020102fc(e->f[4]));
        func_020102c4(a2, &L2d4);
    }

    func_0200fdf4(&L170);
    func_0200fdf4(&L16c);
    func_0200fdf4(&L168);
    if (cam->flagb0) {
        func_020104ac(&cam->s40, F(e->f[0]), F(0));
        func_020104ac(&cam->s48, F(e->f[6]), F(0));
        func_020104ac(&cam->s58, F(0), F(0));
        func_020104ac(&cam->s50, F(0), F(0));
    } else {
        func_02010350(&cam->s40, func_020116f4(p4) ? e->f[0] : e->f[1], F(0x266, 0), F(0x59a, 0));
        func_0200fdf4(&L164);
        if (func_020116fc(p4)) {
            func_020102a4(&L164, e->f[8]);
        } else if (!func_020116f4(p4)) {
            func_020102a4(&L164, e->f[7]);
        } else {
            func_020102a4(&L164, func_020103a0(func_020115f0(p4), data_02104044));
            if (func_02010294(&L164, &data_02104040))
                func_020115c8(&L164, 0x1000);
            func_020103b0(&L164, func_02010388(e->f[7], e->f[6]));
            func_02010310(&L164, F(e->f[6]));
        }
        func_02010350(&cam->s48, L164, F(0x400, 0), F(0x800, 0));
    }
    func_020102a4(&L170, func_02010348(cam->s40));
    func_020102a4(&L16c, func_02010348(cam->s48));
    func_0200fdf0(&L430);

    flag = FALSE;
    if (func_0201169c(p4)) {
        func_020104ac(&cam->s50, F(0), F(0));
        Offset2(&L430, &L46c, &L478, func_020102fc(L16c), func_020102fc(L170),
                &L2c8, &L2bc, &L2b0, &L2a4);
        flag = func_02011710(p4);
    } else if (func_0201171c(p4)) {
        func_0201032c(a2, &L46c);
        func_02011528(&L298, (func_02011a30(&L28c, &cam->body8), &L28c), func_020102fc(e->f[3]));
        func_020102c4(a2, &L298);
        Offset3(&L430, &L46c, &L478, func_020102fc(e->f[9]), func_020102fc(e->f[2]), func_020102fc(cam->fa8),
                &L280, &L274, &L268, &L25c, &L250, &L244, &L238);
        func_02011740(&cam->fa8, 0x66);
        if (func_02010294(&cam->fa8, &data_02104000))
            func_020115c8(&cam->fa8, 0x1000);
        func_020104ac(&cam->s50, F(0), F(0));
    } else {
        if (!(data_02114668 & 1)) {
            func_0200fdf4(&data_02114664);
            data_02114668 |= 1;
        }
        if (func_02011748(p4) && func_0201177c(func_020117a0(p4))) {
            func_02010774(&L424, func_0201173c(&L478));
            func_020117b4(&L22c, func_020117a0(p4));
            func_020115c8(&data_02114664,
                (s32)((_ull_mul(func_020ce1dc(func_020117a8(&L424, &L22c)), 0x6487fULL) + 0x80000ULL) >> 20) - 0x1922);
            func_02010300(&data_02114664, -0x1400);
            flag = FALSE;
        } else {
            func_020104ec(&data_02114664, 0);
            if (func_02011804(p4)) {
                if (func_020102fc(func_020115f0(p4)) != 0) {
                    flag = TRUE;
                    goto join;
                }
            }
            flag = FALSE;
        }
    join:
        func_02010350(&cam->s50, data_02114664, F(data_02104064, 0), F(data_02104060, 0));
        func_02011528(&L418, (func_02011810(&L220, func_02011580(&L478)), &L220), func_020102fc(L16c));
        if (func_0201176c(func_02010348(cam->s50), data_02104038)) {
            func_02010774(&L40c, func_02011584(&L478));
            ax = func_020115fc(&L40c);
            s = func_020102fc(func_02011600(func_02010348(cam->s50)));
            c = func_020102fc(func_02011648(func_02010348(cam->s50)));
            func_020cc738(&L3e8, ax, s, c);
            func_020ccd04(func_020115fc(&L418), &L3e8, func_02011698(&L418));
        }
        func_02011528(&L214, func_02011584(&L478), func_020102fc(L170));
        func_020102c4(&L418, &L214);
        func_020114f0(&L208, &L46c, &L418);
        func_0201032c(&L430, &L208);
    }

    func_0200fdf4(&L160);
    F L15c(0);
    func_02011860(&L1f0, cam->obj);
    func_020114f0(&L1e4, &L46c, func_02011584(&L478));
    func_0201182c(&L1fc, &L1f0, &L1e4);
    if (func_020117a8(&L1fc, func_02011584(&L478)) < 0 || found) {
        func_020115c8(&L160, 0x600);
        cam->cntac = 10;
    } else if (cam->cntac != 0) {
        func_020115c8(&L160, 0x600);
        cam->cntac = cam->cntac - 1;
    } else {
        if (func_0201169c(p4))
            func_020115c8(&L160, 0xe00);
        else
            func_020115c8(&L160, 0x466);
    }

    if (flag || cam->cntac != 0) {
        func_02010350(&cam->s58, F(0x23000, 0), F(0x100, 0), F(0x800, 0));
    } else {
        func_02010350(&cam->s58, F(0, 0), F(0x100, 0), F(0x800, 0));
    }
    func_020102a4(&L168, func_02010348(cam->s58));
    func_02011528(&L1d8, func_02011584(&L478), func_020102fc(func_02010394(L168, L15c)));
    func_020102c4(&L430, &L1d8);
    func_0201182c(&L1cc, &L430, a2);
    func_02010774(&L3dc, func_020102ac(&L1cc));
    if (cam->flagb0) {
        func_020104dc(&L1b4, 0);
        func_02010774(&L1c0, &L3dc);
        func_02011a40(&cam->body20, &L1c0, &L1b4);
    } else {
        func_020118d0(&cam->body20, &L3dc, F(L160), F(0x400, 0));
    }
    if (func_020116d4(&cam->fa4, &data_02104034)) {
        func_02011a30(&L1a8, &cam->body20);
        ax = func_020115fc(&L1a8);
        s = func_02011638(func_020102fc(cam->fa4));
        c = func_02011684(func_020102fc(cam->fa4));
        func_020cc738(&L3b8, ax, s, c);
        func_020ccd04(func_020115fc(a3), &L3b8, func_02011698(a3));
    }
    func_0201182c(&L178, &L430, &L46c);
    func_02011528(&L190, (func_02011a30(&L184, &cam->body20), &L184), func_02011870(&L178));
    func_020114f0(&L19c, &L46c, &L190);
    func_0201032c(a1, &L19c);

    F L158(0x1c000, 0);
    F L154(0xa000, 0);
    F L150(0x37000, 0);
    F L14c(0x14000, 0);
    F L148(0x22000, 0);
    F L144(0x10a, 0);
    F L140(0x666, 0);
    if (cam->flagb0) {
        func_020104ac(&cam->s38, F(L158), F(0));
    } else {
        F L13c;
        func_0200fdf4(&L13c);
        if (func_0201187c(p4)) {
            func_020102a4(&L13c, L14c);
        } else if (func_020115cc(p4)) {
            if (func_020118a0(p4) == 1) {
                if (func_020118ac(p4) < 0x14)
                    func_020102a4(&L13c, L150);
                else
                    func_020102a4(&L13c, L154);
            } else {
                func_020102a4(&L13c, L158);
            }
        } else if (func_020118a0(p4) == 1) {
            if (func_020118ac(p4) < 0x14)
                func_020102a4(&L13c, L150);
            else
                func_020102a4(&L13c, L154);
        } else if (func_020118a0(p4) == 2) {
            func_020102a4(&L13c, L148);
        } else {
            func_020102a4(&L13c, L158);
        }
        func_02010350(&cam->s38, L13c, F(L144), F(L140));
    }
    func_020102a4(a4, func_02010348(cam->s38));
    cam->flagb0 = 0;
}

#pragma thumb reset
