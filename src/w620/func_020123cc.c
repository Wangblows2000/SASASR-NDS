// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} Vec_020123cc;

typedef struct {
    fx32 m[9];
} Mtx_020123cc;

struct Hash_020123cc;
extern "C" u32 func_0203b000(Hash_020123cc *, const char *);

struct Hash_020123cc {
    u32 v;
    Hash_020123cc() {}
    Hash_020123cc(const char *s) { v = func_0203b000(this, s); }
    Hash_020123cc(const Hash_020123cc &o) : v(o.v) {}
    bool operator==(const Hash_020123cc &o) const { return v == o.v; }
};

struct Tgt_020123cc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Hash_020123cc v4();
    Vec_020123cc pos;
    Mtx_020123cc rot;
    u8 pad34[0xa4];
    Mtx_020123cc rot2;
    u8 padfc[0xb5c - 0xfc];
    s32 fb5c;
};

typedef struct {
    u8 pad0[0x24];
    Tgt_020123cc *f24;
} Mgr_020123cc;

typedef struct {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    u8 pad34[8];
    s32 f3c;
    s32 f40;
} Pad_020123cc;

typedef struct {
    u8 pad0[0x20];
    fx32 f20;
    fx32 f24;
    s32 f28;
} Cfg_020123cc;

typedef struct {
    void *vt;
    Mgr_020123cc *owner;
    u8 f8;
    u8 pad9[3];
    s32 fc;
    s32 f10;
    fx32 f14;
    Mtx_020123cc rot;
    s32 f3c;
    s32 f40;
    u8 f44;
} UnkStruct_020123cc;

extern "C" {
extern char data_021040cc[];
extern Pad_020123cc *data_02114f18;
extern void *data_021151ec;
extern Cfg_020123cc data_02103ff4;
extern s16 data_020fe5b8[];
u32 func_0203b000(Hash_020123cc *, const char *);
void func_01ffe95c(const Mtx_020123cc *, const Mtx_020123cc *, fx32, Mtx_020123cc *);
s32 func_0203c8f8(void *);
void func_0203c8fc(void *, s32);
void func_020cc704(Mtx_020123cc *, fx16, fx16);
void func_020cc6e8(Mtx_020123cc *, fx16, fx16);
void func_01ffeb98(const Mtx_020123cc *, const Mtx_020123cc *, Mtx_020123cc *);
void func_020ccd04(const Vec_020123cc *, const Mtx_020123cc *, Vec_020123cc *);

static inline BOOL HeldA(void) {
    Pad_020123cc *p = data_02114f18;
    if (func_0203c8f8(data_021151ec) == 0) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (p->f2c != 0) return TRUE;
    return FALSE;
}

static inline BOOL HeldB(void) {
    Pad_020123cc *p = data_02114f18;
    if (func_0203c8f8(data_021151ec) == 0) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (p->f30 != 0) return TRUE;
    return FALSE;
}

static inline s32 StickX(void) {
    Pad_020123cc *p = data_02114f18;
    if (func_0203c8f8(data_021151ec) == 0) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return -1;
    }
    return p->f3c;
}

static inline s32 StickY(void) {
    Pad_020123cc *p = data_02114f18;
    if (func_0203c8f8(data_021151ec) == 0) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return -1;
    }
    return p->f40;
}

static inline void GetRow1(const Mtx_020123cc *m, Vec_020123cc *v) {
    const Vec_020123cc *r = (const Vec_020123cc *)&m->m[3];
    v->x = r->x;
    v->y = r->y;
    v->z = r->z;
}

static inline fx32 MulR(fx32 a, fx32 b) {
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetV(s32 *v, s32 x, s32 y, s32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void VecAdd(const Vec_020123cc *a, const Vec_020123cc *b, Vec_020123cc *ab) {
    SetV((s32 *)ab, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void VecScale(const Vec_020123cc *v, Vec_020123cc *out, fx32 s) {
    SetV((s32 *)out, MulR(v->x, s), MulR(v->y, s), MulR(v->z, s));
}

void func_020123cc(UnkStruct_020123cc *o, Vec_020123cc *pos, Vec_020123cc *at, Vec_020123cc *up, fx32 *fov) {
    Mtx_020123cc tmp;
    Mtx_020123cc m1;
    Mtx_020123cc m2;
    Mtx_020123cc m3;
    Vec_020123cc v;
    fx32 q1[3];
    fx32 q2[3];
    fx32 a[3];
    Tgt_020123cc *tgt;
    bool flag;
    s32 dx;
    s32 dy;
    s32 idx;
    fx32 sc;

    tgt = o->owner->f24;
    tmp = tgt->rot;
    if (tgt->v4() == Hash_020123cc(data_021040cc)) {
        tmp = tgt->rot2;
    }
    if (o->rot.m[0] == 0xabcdef) {
        o->rot = tmp;
    } else {
        func_01ffe95c(&tmp, &o->rot, 0xe66, &o->rot);
    }
    GetRow1(&o->rot, up);
    flag = false;
    if (o->f8 != 0) {
        o->f14 -= 0x19a;
        dx = o->fc;
        dy = o->f10;
        if (o->f3c <= 0xbb80) {
            o->fc = dx + 3;
            if (dy < flag - 1) {
                o->f10 = dy + 1;
            }
        } else {
            if (dx > -500) {
                o->fc = dx - 3;
            }
            if (o->f10 > -15) {
                o->f10 = o->f10 - 1;
            }
        }
        if (*(s32 *)((u8 *)tgt + 0xb5c) > data_02103ff4.f28) {
            flag = true;
        }
    } else {
        if (HeldA()) {
            o->f14 -= 0x1000;
        }
        if (HeldB()) {
            o->f14 += 0x1000;
        }
        if (o->f14 < data_02103ff4.f24) {
            o->f14 = 0x78000;
        }
        dx = StickX();
        dy = StickY();
        if (dx >= 0) {
            dx -= 0x80;
        } else {
            dx = 0;
        }
        if (dy >= 0) {
            dy -= 0x60;
        } else {
            dy = 0;
        }
        dx <<= 1;
        dy <<= 1;
    }
    o->f3c += dx;
    o->f40 += dy;
    if (o->f8 != 0 && o->f3c <= 0x8000) {
        o->f3c = 0x8000;
        o->f8 = 0;
    }
    o->f3c = (u16)o->f3c;
    o->f40 = (u16)o->f40;
    idx = (u16)o->f3c;
    if (flag) {
        idx = (u16)(0x10000 - o->f3c);
    }
    func_020cc704(&m1, data_020fe5b8[(idx >> 4) << 1], data_020fe5b8[(u32)(((idx >> 4) << 1) + 1)]);
    func_020cc6e8(&m2, data_020fe5b8[(o->f40 >> 4) << 1], data_020fe5b8[(u32)(((o->f40 >> 4) << 1) + 1)]);
    func_01ffeb98(&m2, &m1, &m3);
    SetV((s32 *)&v, 0, 0, o->f14);
    func_020ccd04(&v, &m3, &v);
    if (o->f44 != 0) {
        v.x = v.x / 2;
    }
    func_020ccd04(&v, &o->rot, &v);
    VecAdd(&tgt->pos, &v, (Vec_020123cc *)q1);
    *pos = *(Vec_020123cc *)q1;
    sc = data_02103ff4.f20;
    VecScale(up, (Vec_020123cc *)a, sc);
    VecAdd(&tgt->pos, (Vec_020123cc *)a, (Vec_020123cc *)q2);
    *at = *(Vec_020123cc *)q2;
    *fov = 0x14000;
}
}

#pragma thumb reset
