#include <nitro/types.h>
#pragma thumb on
#define ABS_0202cfb0(a) ((a) < 0 ? -(a) : (a))
#define MAX_0202cfb0(a, b) ((a) >= (b) ? (a) : (b))
typedef struct { s32 x, y, z; } Vec_0202cfb0;
typedef struct UnkObj_0202cfb0 UnkObj_0202cfb0;
typedef struct {
    s32 val;
    s32 dist;
    UnkObj_0202cfb0 *who;
} UnkRes_0202cfb0;
struct UnkObj_0202cfb0 {
    u8 pad0[4];
    Vec_0202cfb0 pos;
    u8 pad10[0x668 - 0x10];
    u32 f668;
    s32 f66c;
    s32 f670;
    u8 *f674;
    u8 pad678[4];
    u8 f67c[0x690 - 0x67c];
    UnkRes_0202cfb0 r690;
    u8 pad69c[0x838 - 0x69c];
    s32 f838;
};
typedef struct { u8 pad[0x774]; s32 n; } UnkG6c_0202cfb0;
typedef struct { u8 pad[0x3c]; s32 f3c; s32 f40; } UnkStruct_02105dd0;
extern UnkG6c_0202cfb0 *data_027e006c;
extern UnkObj_0202cfb0 *data_027e0074[];
extern UnkStruct_02105dd0 data_02105dd0;
BOOL func_0202cf00(UnkObj_0202cfb0 *, void *, UnkRes_0202cfb0 *);
void func_0205e194(u32);
void func_0205e1e8(u32, u16);
void func_0205e214(u32, s32 *);
void func_0205e118(u32, s32, s32);
s32 func_020cd8e8(s32, s32);
s32 func_020ce1a4(s32, s32);

static inline s32 Dist_0202cfb0(s32 x, s32 y, s32 z, s32 bx, s32 by, s32 bz) {
    s32 dx = ABS_0202cfb0(x - bx);
    s32 dy = ABS_0202cfb0(y - by);
    s32 dz = ABS_0202cfb0(z - bz);
    return MAX_0202cfb0(dx, MAX_0202cfb0(dy, dz));
}

static inline void CopyRes_0202cfb0(UnkRes_0202cfb0 *d, const UnkRes_0202cfb0 *s) {
    d->val = s->val;
    d->dist = s->dist;
    d->who = s->who;
}

static inline void SetPitch_0202cfb0(u32 id, s32 p) {
    s32 a = p;
    func_0205e214(id, &a);
}

void func_0202cfb0(UnkObj_0202cfb0 *o) {
    UnkRes_0202cfb0 best;
    s32 r2[3];
    s32 i;
    BOOL found;
    s32 x;
    s32 y;
    s32 z;
    best.who = 0;
    best.dist = 0x7fffffff;
    x = o->pos.x;
    y = o->pos.y;
    z = o->pos.z;
    for (i = 0; i < data_027e006c->n; i++) {
        UnkObj_0202cfb0 *e = data_027e0074[i];
        if (e != o) {
            s32 bx = e->pos.x;
            s32 by = e->pos.y;
            s32 bz = e->pos.z;
            s32 d = Dist_0202cfb0(x, y, z, bx, by, bz);
            if (d < best.dist) {
                best.who = e;
                best.val = e->f838;
                best.dist = d;
            }
        }
    }
    found = FALSE;
    if (func_0202cf00(o, &o->f668, &best)) {
        func_0205e194(0xbca8dfba);
        func_0205e194(0xdb9f0605);
        func_0205e194(0x0ed22f21);
        found = TRUE;
    }
    if (o->f674 != 0) {
        u8 *q = o->f674;
        u32 vol = 5000 - o->f668;
        u32 t = o->f670 >> 12;
        s32 v;
        s32 pitch;
        if (t > 200) {
            vol += (t - 200) * 5000 / 1800;
            if (vol > 5000) vol = 5000;
        }
        v = *(s32 *)(q + 0x8c4);
        vol += 100;
        pitch = func_020ce1a4(func_020cd8e8(v - 0x3000, 0x11000), data_02105dd0.f40) + 0x1000;
        if (pitch > data_02105dd0.f3c) pitch = 0x1333;
        if (v < 0x3000) vol = 10000;
        func_0205e1e8(0xbca8dfba, vol);
        SetPitch_0202cfb0(0xbca8dfba, pitch);
        func_0205e1e8(0xdb9f0605, vol);
        SetPitch_0202cfb0(0xdb9f0605, pitch);
        func_0205e1e8(0x0ed22f21, vol);
        SetPitch_0202cfb0(0x0ed22f21, pitch);
        if (found == TRUE) {
            switch (o->f66c) {
            case 2:
                func_0205e118(0xbca8dfba, 0, 0);
                break;
            case 1:
                func_0205e118(0xdb9f0605, 0, 0);
                break;
            case 3:
                func_0205e118(0x0ed22f21, 0, 0);
                break;
            }
        }
    }
    func_0202cf00(o, o->f67c, &o->r690);
    r2[1] = 0x7d0000;
    r2[2] = 0;
    CopyRes_0202cfb0(&o->r690, (UnkRes_0202cfb0 *)r2);
}
#pragma thumb reset
