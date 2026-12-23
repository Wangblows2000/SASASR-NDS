// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// data: 0x02106398-0x02106464
/* The strings in that range are literals here: extern arrays give different tail merging and scheduling. */
#include <nitro/types.h>

struct H_02024b34;
extern "C" u32 func_0203b000(H_02024b34 *h, const char *s);

struct H_02024b34 {
    u32 v;
    H_02024b34() { v = (u32)-1; }
    H_02024b34(const char *s) { v = func_0203b000(this, s); }
    void Set(const char *s) { v = func_0203b000(this, s); }
};

typedef struct {
    fx32 x, y, z;
} Vec_02024b34;
typedef struct {
    fx32 m[9];
} Mtx_02024b34;
struct VecC_02024b34 {
    fx32 x, y, z;
    VecC_02024b34() {}
    /* the cast keeps temporaries in memory */
    VecC_02024b34(fx32 ax, fx32 ay, fx32 az) {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    VecC_02024b34 &operator=(const VecC_02024b34 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Sub14_02024b34 {
    struct {
        u8 pad0[0xd];
        u8 fd;
        u8 pad[0x20 - 0xe];
        u8 *f20;
    } *f0;
    u8 pad4[4];
    struct {
        u8 pad0[0x20];
        u8 *f20;
        u8 pad24[0x48 - 0x24];
        u8 b48;
    } *f8;
    fx32 fc;
    struct {
        u8 pad0[0x48];
        u8 b48;
    } *f10;
    fx32 f14;
};

struct Sub40_02024b34 {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x10 - 0xf];
    s32 f10;
    Sub14_02024b34 *f14;
    u8 pad18[0x1c - 0x18];
    s32 f1c;
    void *f20;
    void *f24;
    u8 b2c_pad[0x2c - 0x28];
    u8 b2c;
    u8 b2d;
    u8 pad2e[0x44 - 0x2e];
    s32 f44;
    u8 pad48[0x7c - 0x48];
    void *f7c;
    void *f80;
};

struct Unit_02024b34 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38(int);
    u8 pad4[0x34 - 4];
    VecC_02024b34 scale;
    Sub40_02024b34 *f40;
    void SetScale(const VecC_02024b34 &v) {
        scale.x = v.x;
        scale.y = v.y;
        scale.z = v.z;
    }
};

struct S24_02024b34 {
    u8 pad0[0x18];
    VecC_02024b34 dir;
};

struct Sub4c_02024b34 {
    u8 pad0[0x1c];
    VecC_02024b34 scale;
    void SetScale(const VecC_02024b34 &v) {
        scale.x = v.x;
        scale.y = v.y;
        scale.z = v.z;
    }
};

struct Params_02024b34 {
    H_02024b34 h;
    const char *name;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 f14;
    u32 f18;
};

struct Params2_02024b34 {
    s32 idx;
    H_02024b34 h;
    const char *name;
    u32 fc;
    u32 f10;
    u32 f14;
};

struct Arg_02024b34 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
};

struct Ent_02024b34 {
    u32 f0;
    u8 b4;
    u8 pad5;
    u16 h6;
    u8 data8[1];
};

struct Tbl_02024b34 {
    const char *f0;
    fx32 f4;
    fx32 f8;
    s32 fc;
    const char *f10;
    const char *f14;
};

typedef struct {
    u32 x, y;
} Rand_02024b34;

#define W(o) (*(s32 *)((u8 *)this_ + (o)))
#define B(o) (*(u8 *)((u8 *)this_ + (o)))
#define H(o) (*(u16 *)((u8 *)this_ + (o)))
#define V(o) (*(VecC_02024b34 *)((u8 *)this_ + (o)))
#define HSH(o) (*(H_02024b34 *)((u8 *)this_ + (o)))
#define U(o) (*(Unit_02024b34 **)((u8 *)this_ + (o)))

struct Hit_02024b34 {
    VecC_02024b34 pos;
    s32 fc[7];
};

extern "C" {
extern char data_02106310[];
extern char data_0210631c[];
extern char data_02106324[];
extern char data_0210632c[];
extern char data_02106334[];
extern char data_0210633c[];
extern char data_0210634c[];
extern char data_02106358[];
extern char data_02106360[];
extern char data_02106368[];
extern char data_02106384[];
extern char data_0210638c[];
extern char data_02106464[];
extern Tbl_02024b34 data_02106130[];
extern VecC_02024b34 data_02107b84;
extern VecC_02024b34 data_02114dc0[];
extern const char *data_02105f44[];
extern struct {
    u8 pad[0x14];
    fx32 f14;
    fx32 f18;
} data_02105ed0;
extern Mtx_02024b34 data_020ec77c;
extern void *data_027e0060;
extern u8 *data_027e0064;
extern u8 *data_027e006c;
extern u8 *data_027e0070;
extern struct {
    s32 f0;
    u8 pad[8];
    u8 *fc;
} *data_027e0094;
extern void *data_027e0188;
extern void *data_027e018c;
extern void *data_021145cc;
extern void *data_021145c4;
extern void *data_02114600;
extern void *data_02114d7c;
extern void *data_021151ec;
extern u8 data_02114d90[];
extern void *data_021189c0;
extern void *(*data_0211399c)(u32, u32, u32);
extern void *(*data_021139a4)(u32, u32, u32);
extern struct {
    u8 pad[4];
    void *f4;
    void *f8;
} data_02114d84;
void func_0202b8ac(void);
Unit_02024b34 *func_0200f174(void *g, H_02024b34 h, H_02024b34 n, void *p);
void *func_02038328(u32 size);
void *func_02038338(u32 size);
void *func_0201ad48(void *p, void *o);
void *func_02019530(void *p, void *o);
void *func_0201b280(void *p, void *o);
void *func_0202df30(void *p, void *o);
void *func_0203c6cc(void *p, void *o, s32 a, s32 b, s32 c);
void *func_0200d278(void *p);
BOOL func_02042fb8(void *g);
void func_02005810(void *g, H_02024b34 h, const char *s);
BOOL func_02005f1c(void *g, H_02024b34 h, H_02024b34 n);
Ent_02024b34 *func_02005b18(void *g, H_02024b34 h, H_02024b34 n);
void func_02005c60(void *g, H_02024b34 h, H_02024b34 n);
void func_02005aac(void *g, H_02024b34 h);
void func_020051b0(void *g, void *m);
void func_02027664(void *o);
void func_020d680c(char *buf, const char *fmt, ...);
void func_0200ef1c(void *o, const Arg_02024b34 *a);
void func_0200efb4(void *o, H_02024b34 h, const char *s, s32 n);
void func_0200ef88(void *o);
s32 func_02038788(void *m, H_02024b34 h);
BOOL func_02015218(void *g, u8 v);
u8 func_020151cc(void *g, u8 v);
s32 func_02015180(void *g, u8 v);
void func_020150d0(void *a, void *b);
void *func_02039478(void *m);
void *func_020383d0(H_02024b34 h, const char *s, void *a, H_02024b34 b, u8 c, u8 d);
void func_020d5368(const void *src, void *dst, u32 n);
s32 func_0204dc58(void *g, s32 v);
void *func_020031ac(H_02024b34 h, H_02024b34 n, H_02024b34 a, s32 b);
void func_02039598(void *m);
void func_02004c2c(void *a, void *b, fx32 c, s32 d);
void func_02039b7c(void *g, void *m, s32 v);
void func_0200d298(void *p, s32 a, void *b, const char *s);
void func_0200d360(void *p, s32 a);
void func_0200cc90(void *g, void *p);
void *func_02020730(void *g);
BOOL func_020207e8(void *g);
u32 func_0201fa44(void *p);
s32 func_0201fa48(void *p, u32 i);
s32 func_0201fa5c(void *p, u32 i);
BOOL func_01ffe080(void *g, const Vec_02024b34 *pos, const VecC_02024b34 &d, s32 a, Hit_02024b34 *out, s32 b);
u16 func_020cdfbc(fx32 a, fx32 b);
s64 func_020cdf58(u16 a);
s64 func_020cdef0(u16 a);
void func_020cc704(void *m, fx32 s, fx32 c);
void func_0201892c(void *o);
s32 func_020339e8(void *g, Vec_02024b34 *pos);
void func_0203c910(void *g, void *a, const char *b, const char *c, s32 d, s32 e);
void func_02039958(void *m, Vec_02024b34 *a, Vec_02024b34 *b);
fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cd8e8(fx32 a, fx32 b);
void func_020208cc(void *p, void *o);
void func_020cc6a8(void *m);
void func_02056ff4(char *buf, u32 n, const char *fmt, ...);
BOOL func_020052e4(char *buf);
}

static inline void SetCb(Sub40_02024b34 *s, void *cb, void *arg) {
    s->f7c = cb;
    s->f80 = arg;
}

/* 64-bit LCG state */
struct Rnd {
    u64 x, m, a;
    void Init(u64 s) {
        x = s;
        m = 0x5d588b656c078965ULL;
        a = 0x269ec3ULL;
    }
};
static inline int Min(int a, int b) {
    return a > b ? b : a;
}
static inline void InitHist(void *this_) {
    s32 i;
    s32 cell = func_020339e8(data_027e0070, (Vec_02024b34 *)((u8 *)this_ + 4));
    W(0xb48) = 0;
    for (i = 0; i < 5; i++) {

        *(s32 *)((u8 *)this_ + i * 0x14 + 0xae4) = cell;
        *(s32 *)((u8 *)this_ + i * 0x14 + 0xaec) = W(0x4);
        *(s32 *)((u8 *)this_ + i * 0x14 + 0xaf0) = W(0x8);
        *(s32 *)((u8 *)this_ + i * 0x14 + 0xaf4) = W(0xc);
        *(s32 *)((u8 *)this_ + i * 0x14 + 0xae8) = (W(0xac4) != 1) ? W(0xac0) - 1 : W(0xac0);
    }
}
struct S14 {
    s32 cell;
    s32 f4;
    VecC_02024b34 pos;
};
struct SA {
    u8 p[0xae4];
    S14 h[5];
};
/* 4-byte handle passed by value through a constructed temporary */
struct Tx_02024b34 {
    u32 v;
    Tx_02024b34(u32 a) { v = a; }
};
static inline void SetTex_02024b34(u8 *p, Tx_02024b34 t) {
    *(Tx_02024b34 *)(p + 0x438) = t;
}
#pragma thumb on
extern "C" void func_02024b34(void *this_, const Arg_02024b34 &a) {
    s32 i;

    ((Rnd *)((u8 *)this_ + 0xa80))->Init(0x14a0e234f92b44c1ULL);
    {
        W(0x83c) = a.f4;
        W(0x834) = a.f0;
        W(0x838) = data_02106130[a.f4].fc;
        W(0x69c) = a.f8;
        W(0xba0) = a.fc;
        B(0xba4) = 0;
        B(0xba5) = 0;
        W(0x140) = a.f8 & 3;
        W(0x144) = a.f8 & 3;
        W(0x6a4) = 0;
        switch (a.f0) {
        case 0: {
            void *q = func_02038328(0x44);
            if (q)
                q = func_0201ad48(q, this_);
            W(0x6a0) = (s32)q;
            q = func_02038328(0xb4);
            if (q)
                q = func_02019530(q, this_);
            W(0x6a4) = (s32)q;
            if (func_02042fb8(data_027e018c))
                *((u8 *)W(0x6a4) + 0x98) = 1;
            break;
        }
        case 1: {
            void *q = func_02038328(0xb4);
            if (q)
                q = func_02019530(q, this_);
            W(0x6a0) = (s32)q;
            break;
        }
        case 2: {
            void *q = func_02038328(0x8c4);
            if (q)
                q = func_0201b280(q, this_);
            W(0x6a0) = (s32)q;
            break;
        }
        default:
            W(0x6a0) = 0;
            break;
        }
    }
    W(0xa60) = 0;
    W(0xa64) = 0;
    W(0xa68) = 0;
    W(0xa6c) = 0;
    W(0xa70) = 0;
    W(0xa74) = 0;
    W(0x8c4) = 0;
    W(0x8e4) = 0;
    W(0x8e8) = 0;
    W(0x8ec) = 0;
    W(0x8f0) = 0;
    W(0x8c8) = 0;
    W(0xa7c) = 0;
    W(0x900) = 0;
    W(0x9b0) = 0;
    W(0x9b4) = 0;
    W(0xb4c) = 0;
    W(0x84c) = 0;
    B(0x8a8) = 0;
    W(0x7fc) = 0;
    W(0x800) = 0;
    W(0x8ac) = 0;
    W(0x854) = 0;
    B(0x984) = 0;
    B(0x85a) = 0;
    B(0x8c0) = 0;
    W(0x8d4) = 0;
    W(0x8d8) = 0;
    W(0x8dc) = 0;
    W(0x8e0) = 0;
    W(0x8bc) = 0;
    W(0x86c) = 0x1000;
    B(0x904) = 0;
    W(0x908) = 0;
    W(0x90c) = 0;
    W(0x85c) = 0;
    W(0x860) = 0;
    W(0x664) = 0;
    B(0x658) = 0;
    W(0x65c) = 0;
    B(0x660) = 0;
    B(0x661) = 0;
    W(0x9b8) = 0;
    B(0x9bc) = 0;
    B(0x9bd) = 0;
    B(0x9be) = 0;
    B(0x9bf) = 1;
    W(0x9c0) = 0;
    W(0x9c4) = 0;
    W(0x9c8) = 0;
    W(0x9cc) = 0;
    W(0x840) = 0;
    B(0x844) = 0;
    B(0x845) = 0;
    B(0x846) = 0;
    W(0x850) = 0;
    B(0x866) = 0;
    B(0xa78) = 0;
    B(0x858) = 0;
    B(0x859) = 0;
    B(0x870) = 0;
    W(0x874) = 0;
    W(0x890) = 0;
    W(0x88c) = 0;
    W(0x888) = 0;
    B(0x896) = 0;
    B(0x895) = B(0x896);
    B(0x894) = B(0x895);
    W(0x878) = 0;
    B(0x87c) = 0;
    B(0xb60) = 0;
    B(0x87d) = 0;
    B(0x87e) = 0;
    W(0x880) = 0;
    W(0x884) = 0;
    W(0x898) = 0;
    W(0x8a4) = 0;
    W(0x958) = 0;
    B(0x974) = 0;
    W(0x89c) = 0;
    W(0x8a0) = 0;
    B(0xc50) = 0;
    B(0xb61) = 0;
    B(0xb62) = 1;
    B(0x810) = 1;
    W(0xad0) = 0;
    W(0x910) = 0;
    W(0x914) = 0;
    W(0x918) = 0;
    W(0x80c) = 0;
    W(0x808) = 0;
    W(0x804) = 0;
    W(0xa54) = 0;
    W(0xa58) = 0;
    W(0xa5c) = 0;
    W(0x91c) = 0;
    W(0x924) = 0;
    W(0x928) = 0;
    W(0x930) = 0;
    W(0x934) = -1;
    W(0x938) = 0;
    W(0x93c) = 0;
    W(0x940) = 0;
    W(0x944) = 0;
    W(0x950) = 0;
    W(0x954) = 0;
    W(0x95c) = 0;
    W(0x94c) = 0;
    W(0x960) = 0;
    W(0x964) = 0;
    W(0x968) = 0;
    W(0x96c) = 0;
    B(0x970) = 0;
    H(0x972) = 0;
    W(0x798) = 0;

    Params_02024b34 p;
    p.f10 = 1;
    p.f8 = 0;
    p.fc = 0;
    p.f14 = 0;
    p.f18 = 0;
    p.h.Set(data_02106310);
    p.name = data_0210631c;
    U(0x770) = func_0200f174(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
    U(0x770)->f40->f44 = 0x1ec;
    U(0x770)->v38(0);

    p.h.Set(data_02106310);
    p.name = data_0210632c;
    U(0x7a0) = func_0200f174(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
    U(0x7a0)->f40->f44 = 0xcd;
    U(0x7a0)->SetScale(VecC_02024b34(0x2000, 0x2000, 0x2000));
    U(0x7a0)->f40->f14->f0->fd = 1;
    U(0x7a0)->f40->fe = 2;
    U(0x7a0)->v38(0);
    H(0x7a4) = 0x3c1f;
    func_02005810(data_021145cc, H_02024b34(data_02106334), data_0210633c);

    p.h.Set(data_02106334);
    p.name = data_0210634c;
    p.f14 = 1;
    U(0x79c) = func_0200f174(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
    U(0x79c)->f40->f44 = 0xcd;
    U(0x79c)->v38(0);
    U(0x79c)->SetScale(VecC_02024b34(0xa000, 0xa000, 0xa000));
    U(0x79c)->f40->f14->f0->fd = 1;

    p.h.Set(data_02106358);
    p.name = data_02106360;
    p.f14 = 0;
    U(0x774) = func_0200f174(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
    U(0x774)->f40->f44 = 0x1ec;
    V(0x77c) = data_02107b84;
    V(0x788) = data_02114dc0[W(0x83c)];
    H(0x794) = 0x3ff;
    H(0x796) = 0x1f;
    if (W(0x788) > 0) {
        U(0x778) = func_0200f174(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
        U(0x778)->f40->f44 = 0xcd;
        U(0x778)->v38(0);
    } else {
        W(0x778) = 0;
    }
    if (U(0x774))
        U(0x774)->f40->fe = 2;
    if (U(0x778))
        U(0x778)->f40->fe = 2;
    W(0x7a8) = 0;
    W(0x7ac) = 0;
    W(0x7b0) = 0;
    B(0x975) = 0;
    W(0x868) = 0x1000;
    B(0xc58) = 0;
    {
        u8 k;
        for (k = 0; k < 2; k++) {
            *(s32 *)((u8 *)this_ + k * 8 + 0xc5c) = 0;
            *(s32 *)((u8 *)this_ + k * 8 + 0xc60) = 0;
        }
    }
    W(0x8f4) = 0;
    W(0x814) = 0;
    W(0x818) = 0;
    B(0xb70) = 0;
    W(0xb74) = 0;
    W(0x81c) = 0;
    W(0x820) = 0;
    func_02027664(this_);
    char name[0x40];
    {
        func_020d680c(name, data_02106368, data_02106130[a.f4].f0);
        func_02005810(data_021145cc, H_02024b34(data_02106130[a.f4].f0), name);
    }
    func_0200ef1c(this_, &a);
    func_0200efb4(this_, H_02024b34(data_02106130[a.f4].f0), data_02106384, 1);
    ((Unit_02024b34 *)this_)->f40->f44 = 0x1ec;
    ((Unit_02024b34 *)this_)->f40->b2c = 1;
    ((Unit_02024b34 *)this_)->f40->fe = 2;
    ((Unit_02024b34 *)this_)->f40->b2d = 0;
    if (W(0x838) == 3 || W(0x838) == 1) {
        ((Unit_02024b34 *)this_)->f40->f20 = (u8 *)this_ + 0xa00;
        ((Unit_02024b34 *)this_)->f40->f24 = (u8 *)this_ + 0xa0c;
    }
    if (data_027e0064[0xbcd] == 0 &&
        func_02005f1c(data_021145cc, H_02024b34(data_02106130[W(0x83c)].f0), H_02024b34(data_0210638c)))
        B(0xc51) = 1;
    else
        B(0xc51) = 0;
    W(0xc4c) = 0;
    if (data_027e0064[0xbcd] == 0 && W(0x69c) == 0) {
        data_02114d84.f8 = data_0211399c(0x6c00, 0, 0);
        data_02114d84.f4 = data_021139a4(0x800, 0, 0);
    }
    B(0xc52) = 0;
    W(0xc54) = 0xc8000;
    {
        Sub40_02024b34 *s40 = ((Unit_02024b34 *)this_)->f40;
        if (s40->f1c > 2) {
            s40->f14->fc = W(0xc54) + 0x5a000;
            ((Unit_02024b34 *)this_)->f40->f14->f14 = W(0xc54) + 0x122000;
            s32 r = func_02038788(((Unit_02024b34 *)this_)->f40->f14->f0, H_02024b34("Chassis"));
            if (r < 0) {
                H_02024b34 h2;
                if (W(0x838) == 2) {
                    h2.Set("Car");
                } else if (W(0x838) == 1) {
                    if (W(0x83c) == 0xc) {
                        h2.Set("Ship");
                    } else if (W(0x83c) == 0x12) {
                        h2.Set("Rocket");
                    } else if (W(0x83c) == 0xb) {
                        h2.Set("MainBody");
                    } else {
                        h2.Set("Plane");
                    }
                } else if (W(0x838) == 3) {
                    h2.Set("Bike");
                }
                r = func_02038788(((Unit_02024b34 *)this_)->f40->f14->f0, h2);
            }
            if (r >= 0) {
                u8 rb = (u8)r;
                Sub14_02024b34 *s14;
                ((Unit_02024b34 *)this_)->f40->f14->f8->b48 = rb;
                s14 = ((Unit_02024b34 *)this_)->f40->f14;
                SetTex_02024b34(s14->f8->f20, Tx_02024b34(*(u32 *)(s14->f0->f20 + r * 4 + 0x438)));
                ((Unit_02024b34 *)this_)->f40->f14->f10->b48 = rb;
                s14 = ((Unit_02024b34 *)this_)->f40->f14;
                SetTex_02024b34(s14->f8->f20, Tx_02024b34(*(u32 *)(s14->f0->f20 + r * 4 + 0x438)));
            }
        }
    }
    W(0xbf0) = 0;
    W(0xbe8) = 0;
    B(0xc3c) = 0;
    if (a.f10 != 0) {
        u8 x;
        void *q;
        char buf[0x20];
        Ent_02024b34 *ent;
        BOOL found;
        s32 v;
        W(0xc40) = 0;
        W(0xc44) = 0x1000;
        W(0xc48) = 0;
        found = FALSE;
        v = *(s32 *)(data_027e0064 + 0xbd8);
        ent = 0;
        if (!func_02015218(data_027e0064 + 0x58, (u8)v)) {
            func_02005810(data_021145cc, H_02024b34("GHOSTS"), "Ghosts/Ghosts.pkg");
            func_020d680c(buf, "TRACK%d", v);
            if (func_02005f1c(data_021145cc, H_02024b34("GHOSTS"), H_02024b34(buf))) {
                ent = func_02005b18(data_021145cc, H_02024b34("GHOSTS"), H_02024b34(buf));
                x = ent->b4;
            } else {
                x = (u8)W(0x83c);
            }
            found = TRUE;
        } else {
            x = func_020151cc(data_027e0064 + 0x58, (u8)v);
        }
        W(0xc38) = x;
        q = func_02039478(((Unit_02024b34 *)this_)->f40->f14->f0);
        W(0xbe0) = (s32)q;
        ((void **)q)[8] = (u8 *)this_ + 0xbf4;
        ((void **)q)[9] = (u8 *)this_ + 0xc00;
        ((void **)q)[10] = (u8 *)this_ + 0x34;
        {
            s32 sel = W(0xc38);
            if (sel == W(0x83c)) {
                W(0xbdc) = (s32)func_02039478(((Unit_02024b34 *)this_)->f40->f14->f0);
            } else {
                void *m;
                func_020d680c(name, data_02106368, data_02106130[sel].f0);
                func_02005810(data_021145cc, H_02024b34(data_02106130[W(0xc38)].f0), name);
                m = func_020383d0(H_02024b34(data_02106130[W(0xc38)].f0), data_02106384, 0, H_02024b34(), 0, 0);
                W(0xbdc) = (s32)func_02039478(m);
                if (m)
                    func_020051b0(data_021145c4, m);
            }
        }
        q = (void *)W(0xbdc);
        ((void **)q)[8] = (u8 *)this_ + 0xbf4;
        ((void **)q)[9] = (u8 *)this_ + 0xc00;
        ((void **)q)[10] = (u8 *)this_ + 0x34;
        W(0xbec) = (s32)func_02038338(0xfa0);
        W(0xbe4) = (s32)func_02038338(0xfa0);
        if (found) {
            if (ent) {
                u32 n = Min(ent->h6, 0x800);
                W(0xbf0) = n >> 3;
                func_020d5368(ent->data8, (void *)W(0xbec), n);
                W(0xaa4) = ent->f0;
                W(0xaa0) = func_0204dc58(data_021189c0, v);
                { func_02005c60(data_021145cc, H_02024b34("GHOSTS"), H_02024b34(buf)); }
            } else {
                W(0xbf0) = 0;
                W(0xaa4) = -1;
            }
            func_02005aac(data_021145cc, H_02024b34("GHOSTS"));
        } else {
            u32 n = Min(*(u16 *)(data_027e0064 + 0xc08), 0x800);
            W(0xbf0) = n >> 3;
            func_020d5368(data_027e0064 + 0xc0a, (void *)W(0xbec), n);
            W(0xaa4) = func_02015180(data_027e0064 + 0x58, (u8)v);
        }
        for (i = 0; i < 2; i++) {
            u8 *e = (u8 *)this_ + i * 4;
            s32 idx;
            *(*(u8 **)(e + 0xbdc) + 0xe) = 2;
            *(*(u8 **)(e + 0xbdc) + 0x2d) = 0;
            idx = i == 0 ? W(0xc38) : W(0x83c);
            *(void **)(e + 0xc30) =
                func_020031ac(H_02024b34(data_02106130[idx].f0), H_02024b34("STARTANIMS_SPEED1"), H_02024b34(), 1);
            if (*(void **)(e + 0xc30)) {
                func_02039598(*(void **)(e + 0xbdc));
                func_02004c2c(*(void **)(*(u8 **)(e + 0xbdc) + 0x10), *(void **)(e + 0xc30), 0x1000, 0);
            }
            func_02039b7c(data_027e0188, *(void **)(e + 0xbdc), 1);
            *(*(u8 **)(e + 0xbdc) + 4) = 0;
            q = func_02038328(0x14);
            if (q)
                q = func_0200d278(q);
            *(void **)(e + 0xc28) = q;
            func_0200d298(*(void **)(e + 0xc28), 6, *(void **)(e + 0xbdc), data_02106130[idx].f0);
            func_0200d360(*(void **)(e + 0xc28), 0);
            if (data_02114600)
                func_0200cc90(data_02114600, *(void **)(e + 0xc28));
        }
        B(0xc24) = 1;
        B(0xc25) = W(0xbf0) > 0 ? 1 : 0;
    } else {
        W(0xaa4) = -1;
        W(0xbe4) = 0;
        W(0xbec) = 0;
        for (i = 0; i < 2; i++) {
            W(0xbdc + i * 4) = 0;
            W(0xc30 + i * 4) = 0;
            W(0xc28 + i * 4) = 0;
        }
        B(0xc24) = 0;
        B(0xc25) = 0;
        W(0xc38) = W(0x83c);
    }
    {
        void *q = func_02038328(0x11c);
        if (q)
            q = func_0202df30(q, this_);
        W(0x764) = (s32)q;
    }
    W(0x760) = 0;
    if (((Unit_02024b34 *)this_)->f40->f10 != 0) {
        if (W(0x83c) == 8) {
            HSH(0x75c).Set("Car");
        } else if (func_02038788(((Unit_02024b34 *)this_)->f40->f14->f0, H_02024b34("Chassis")) < 0) {
            if (W(0x838) == 2) {
                HSH(0x75c).Set("Car");
            } else if (W(0x838) == 1) {
                if (W(0x83c) == 0xc) {
                    HSH(0x75c).Set("Ship");
                } else if (W(0x83c) == 0x12) {
                    HSH(0x75c).Set("Rocket");
                } else if (W(0x83c) == 0xb) {
                    HSH(0x75c).Set("MainBody");
                } else {
                    HSH(0x75c).Set("Plane");
                }
            } else if (W(0x838) == 3) {
                HSH(0x75c).Set("Bike");
            }
        } else {
            HSH(0x75c).Set("Chassis");
        }
        if (W(0x838) == 2) {
            HSH(0x750).Set("Wheel_FL");
            HSH(0x74c).Set("Wheel_FR");
            HSH(0x754).Set("BackWheels");
            W(0x758) = -1;
        } else if (W(0x838) == 3) {
            HSH(0x750).Set("FWHEEL");
            W(0x74c) = -1;
            HSH(0x754).Set("RWHEEL");
            W(0x758) = -1;
        } else if (W(0x838) == 1) {
            W(0x750) = -1;
            W(0x74c) = -1;
            W(0x754) = -1;
            HSH(0x758).Set(data_0210631c +
                           8); /* "Prop" (data_02106324); naming that symbol again changes register allocation */
        } else {
            goto done;
        }
        SetCb(((Unit_02024b34 *)this_)->f40, (void *)func_0202b8ac, this_);
    }
done:
    func_02039b7c(data_027e0188, ((Unit_02024b34 *)this_)->f40, 0);
    {
        VecC_02024b34 dir;
        if (((u8 *)(data_027e0094->fc + data_027e0094->f0 * 0x28))[0x24] != 0 && data_027e006c[0x890] != 0) {
            V(0x4) = ((VecC_02024b34 *)(data_027e006c + 0x7d0))[a.f8];
            dir = ((S24_02024b34 *)(data_027e006c + 0x800))[a.f8].dir;
        } else {
            void *t = func_02020730(data_02114d7c);
            s32 k = 0;
            if (*(void **)t != 0 && func_020207e8(data_02114d7c)) {
                u32 n = func_0201fa44(t);
                u32 j;
                for (j = 0; j < n; j++) {
                    if (W(0x83c) == func_0201fa48(t, j)) {
                        u8 *g;
                        k = func_0201fa5c(t, j);
                        g = data_027e0070;
                        while (g[0x228 + k] != 0) {
                            k++;
                            if (k == 6)
                                k = 0;
                        }
                        break;
                    }
                }
            } else {
                k = *(s32 *)(data_027e006c + 0x774) - 1 - a.f8;
            }
            data_027e0070[0x228 + k] = 1;
            { V(0x4) = ((VecC_02024b34 *)(data_027e0070 + 0x198))[k]; }
            dir = ((VecC_02024b34 *)(data_027e0070 + 0x1e0))[k];
        }
        {
            Hit_02024b34 out;
            if (func_01ffe080(data_027e0070, (Vec_02024b34 *)((u8 *)this_ + 4), VecC_02024b34(0, -0xa000, 0), 1, &out,
                              0)) {
                V(0x4) = out.pos;
            }
        }
        {
            u16 ang = func_020cdfbc(dir.x, dir.z);
            fx32 cs = (fx32)(func_020cdf58(ang) >> 20);
            fx32 sn = (fx32)(func_020cdef0(ang) >> 20);
            func_020cc704((u8 *)this_ + 0x10, sn, cs);
        }
    }
    func_0201892c(this_);
    InitHist(this_);
    *(Mtx_02024b34 *)((u8 *)this_ + 0xa0c) = *(Mtx_02024b34 *)((u8 *)this_ + 0x10);
    *(Mtx_02024b34 *)((u8 *)this_ + 0x9dc) = *(Mtx_02024b34 *)((u8 *)this_ + 0xa0c);
    *(Mtx_02024b34 *)((u8 *)this_ + 0xa30) = data_020ec77c;
    B(0x97c) = 0;
    if (W(0x834) == 0)
        func_0203c910(data_021151ec, data_02114d90, "Pickup", "CONTROL", 1, 0);
    {
        Tbl_02024b34 *t = &data_02106130[a.f4];
        Vec_02024b34 lo, hi;
        fx32 dz, dx;
        fx32 s;
        func_02039958(((Unit_02024b34 *)this_)->f40, &lo, &hi);
        dz = hi.z - lo.z;
        dx = hi.x - lo.x;
        t->f4 = func_020ce1a4(dx, data_02105ed0.f18);
        t->f8 = func_020cd8e8(dz, dx);
        func_0200ef88(this_);
        s = func_020ce1a4(dx, data_02105ed0.f14);
        { (*(Sub4c_02024b34 **)((u8 *)this_ + 0x4c))->SetScale(VecC_02024b34(s, s, s)); }
    }
    if (W(0x834) == 0 || W(0x834) == 2) {
        Params2_02024b34 p2;
        p2.fc = 0;
        p2.f10 = 0;
        p2.f14 = 1;
        p2.idx = a.f4;
        p2.h.Set(data_02106130[a.f4].f0);
        p2.name = "BASE_ASFX";
        U(0x76c) = func_0200f174(data_027e0060, H_02024b34("ASFXProp"), H_02024b34(), &p2);
        U(0x76c)->f40->f44 = 0x1ec;
        U(0x76c)->v38(0);
    } else {
        W(0x76c) = 0;
    }
    if (W(0x83c) == 0 || (u32)(W(0x83c) - 6) <= 1) {
        void *q = func_02038328(0x1b4);
        if (q)
            q = func_0203c6cc(q, this_, 0x1f, 0x7fff, 0);
        W(0x768) = (s32)q;
        func_02039b7c(data_027e0188, q, 1);
        *((u8 *)W(0x768) + 4) = 0;
    } else {
        W(0x768) = 0;
    }
    W(0xa98) = 0;
    W(0xaa0) = -1;
    W(0xaa8) = 0;
    W(0xab0) = 0;
    W(0xab4) = 0;
    W(0xab8) = -1;
    W(0xabc) = -1;
    W(0xaac) = 0;
    W(0xa9c) = 0;
    if (*(s32 *)(data_027e0064 + 0xb08) == 1) {
        W(0xaa0) = func_0204dc58(data_021189c0, *(s32 *)(data_027e0064 + 0xbd8));
    }
    W(0xac0) = 0;
    W(0xac4) = 0;
    B(0xacc) = 0;
    B(0xacd) = 0;
    B(0xace) = 0;
    W(0xac8) = 0;
    B(0xacf) = 0;
    W(0xb50) = func_020339e8(data_027e0070, (Vec_02024b34 *)((u8 *)this_ + 4));
    W(0xb54) = 0;
    W(0xb58) = 0;
    W(0xb5c) = 0;
    func_020208cc((u8 *)this_ + 0x7b4, this_);
    if (W(0x834) == 0)
        func_0200d298((u8 *)this_ + 0x7e8, 1, this_, data_02106130[a.f4].f0);
    else
        func_0200d298((u8 *)this_ + 0x7e8, 2, this_, data_02106130[a.f4].f0);
    func_0200cc90(data_02114600, (u8 *)this_ + 0x7e8);
    W(0xba8) = 0;
    W(0xbac) = 0;
    W(0xbb0) = 0;
    func_020cc6a8((u8 *)this_ + 0xbb4);
    W(0xb64) = 0;
    W(0xb68) = 0;
    W(0xb6c) = 0;
    W(0xb78) = 0;
    B(0xb7c) = 0;
    B(0xb7d) = 0;
    B(0xb7e) = 0;
    W(0xb80) = 0x3e8000;
    W(0xb84) = 0x1388000;
    W(0xb90) = 0;
    W(0xb94) = 0;
    W(0x824) = 0;
    W(0x828) = 0;
    W(0x82c) = 0;
    W(0x830) = 0;
    {
        BOOL dl = FALSE;
        if (*(u16 *)0x2fffc40 == 2)
            dl = TRUE;
        if (!dl) {
            const char *nm = data_02106130[W(0x83c)].f14;
            s32 j;
            for (j = 0; j < 7; j++) {

                s32 k;
                ((u8 *)this_ + j)[0xb98] = 0;
                for (k = 0; k < 10; k++) {
                    char path[0x40];
                    func_02056ff4(path, 0x3f, data_02106464, nm, nm, data_02105f44[j], k);
                    if (!func_020052e4(path))
                        break;
                }
                ((u8 *)this_ + j)[0xb98] = k;
            }
        }
    }
    W(0xbd8) = 0;
    if (W(0x834) == 0) {
        if (func_02042fb8(data_027e018c)) {
            u8 *p = data_027e0064 + 0x174;
            func_020150d0(p, p + 0xbc);
        } else {
            u8 *p = data_027e0064 + 0x174;
            func_020150d0(p, p + 0xb8);
        }
    }
    W(0x9d0) = 0;
    W(0x9d4) = 0;
    W(0x9d8) = 0;
    B(0xc6c) = 1;
    B(0xc6d) = 1;
    B(0xc6e) = 1;
    B(0xc6f) = 1;
    B(0xc70) = 1;
    B(0xc71) = 1;
    B(0xc72) = 1;
}
#pragma thumb reset
