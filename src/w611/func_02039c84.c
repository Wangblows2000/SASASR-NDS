#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_02039c84;
typedef struct { Vec_02039c84 r[3]; } Mtx_02039c84;

typedef struct {
    Vec_02039c84 pos;
    fx32 fc;
    Vec_02039c84 nrm;
    s32 f1c;
    s32 f20;
    u8 pad24[4];
} Hit_02039c84;

typedef struct {
    Vec_02039c84 pos;
    s16 n[3];
    u8 pad12[0x20 - 0x12];
} Tri_02039c84;

typedef struct { Tri_02039c84 *tris; } TriTbl_02039c84;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_02039c84 *f2658;
} World_02039c84;

typedef struct {
    u8 pad0[8];
    fx32 fovy;
} Proj_02039c84;

typedef struct {
    s32 key[15];    /* 0x00 */
    s32 touchX;     /* 0x3c */
    s32 touchY;     /* 0x40 */
} Pad_02039c84;

typedef struct {
    Vec_02039c84 eye;
    Vec_02039c84 at;
    Vec_02039c84 up;
} View_02039c84;

typedef struct {
    u8 f0;
    u8 pad1[0x2038 - 1];
    View_02039c84 view;     /* 0x2038 */
    s32 mode;               /* 0x205c */
    View_02039c84 game;     /* 0x2060 */
    s32 yaw;                /* 0x2084 */
    s32 pitch;              /* 0x2088 */
    fx32 fovy;              /* 0x208c */
    Vec_02039c84 pos;       /* 0x2090 */
} Cam_02039c84;

extern Pad_02039c84 *data_02114f18;
extern void *data_021151ec;
extern u8 data_02107be8;
extern fx32 data_02107bec;
extern int data_02115118;
extern int data_02115120;
extern Proj_02039c84 *data_027e0098;
extern void *data_027e006c;
extern World_02039c84 *data_027e0070;

s32 func_0203c8f8(void *);
s32 func_0203c8fc(void *, s32);
s64 func_020cdf58(s32 a);
s64 func_020cdef0(s32 a);
void func_020cc704(Mtx_02039c84 *m, fx32 s, fx32 c);
void func_020cc6e8(Mtx_02039c84 *m, fx32 s, fx32 c);
void func_020ccb70(const Mtx_02039c84 *a, const Mtx_02039c84 *b, Mtx_02039c84 *dst);
void func_02039220(Proj_02039c84 *p);
s32 func_020339e8(World_02039c84 *w, Vec_02039c84 *p);
BOOL func_01ffe080(World_02039c84 *w, Vec_02039c84 *a, Vec_02039c84 *d, s32 n, Hit_02039c84 *out, fx32 len);
void func_02033168(World_02039c84 *w, s32 sel);

static inline fx32 FxMul_02039c84(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_02039c84(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline BOOL Held_02039c84(int pad, int k)
{
    Pad_02039c84 *p = data_02114f18;
    if ((pad == 0 && func_0203c8f8(data_021151ec)) || (!func_0203c8fc(data_021151ec, 2) && pad != 0)) {
        return FALSE;
    }
    if (p->key[k] != 0) {
        return TRUE;
    }
    return FALSE;
}

static inline s32 TouchX_02039c84(int pad)
{
    Pad_02039c84 *p = data_02114f18;
    if ((pad == 0 && func_0203c8f8(data_021151ec)) || (!func_0203c8fc(data_021151ec, 2) && pad != 0)) {
        return -1;
    }
    return p->touchX;
}

static inline s32 TouchY_02039c84(int pad)
{
    Pad_02039c84 *p = data_02114f18;
    if ((pad == 0 && func_0203c8f8(data_021151ec)) || (!func_0203c8fc(data_021151ec, 2) && pad != 0)) {
        return -1;
    }
    return p->touchY;
}

static inline void AddEq_02039c84(Vec_02039c84 *a, const Vec_02039c84 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void SubEq_02039c84(Vec_02039c84 *a, const Vec_02039c84 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

#define MUL_02039c84(a, b) ((fx32)(((u64)(s64)(a) * (u64)(s64)(b) + 0x800ULL) >> 12))

static inline void Scale_02039c84(s32 *out, const Vec_02039c84 *v, fx32 s)
{
    Set_02039c84(out, MUL_02039c84(v->x, s), MUL_02039c84(v->y, s), MUL_02039c84(v->z, s));
}

static inline void Add_02039c84(s32 *out, const Vec_02039c84 *a, const Vec_02039c84 *b)
{
    Set_02039c84(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void ScaleN_02039c84(s32 *out, s32 x, s32 y, s32 z, fx32 s)
{
    out[0] = FxMul_02039c84(x, s);
    out[1] = FxMul_02039c84(y, s);
    out[2] = FxMul_02039c84(z, s);
}

static inline void NegN_02039c84(s32 *out, s32 x, s32 y, s32 z)
{
    out[0] = -x;
    out[1] = -y;
    out[2] = -z;
}

static inline void Neg_02039c84(s32 *out, const Vec_02039c84 *v)
{
    Set_02039c84(out, -v->x, -v->y, -v->z);
}

static inline BOOL Probe_02039c84(Vec_02039c84 *pos, Vec_02039c84 *start, Hit_02039c84 *hit)
{
    s32 idx = func_020339e8(data_027e0070, pos);
    Vec_02039c84 dir;
    Vec_02039c84 sc;
    s16 *n;
    s32 nz, ny, nx;
    n = data_027e0070->f2658->tris[idx].n;
    nx = n[0];
    ny = n[1];
    nz = n[2];
    ScaleN_02039c84((s32 *)&sc, nx, ny, nz, data_02107bec);
    Add_02039c84((s32 *)start, &data_027e0070->f2658->tris[idx].pos, &sc);
    NegN_02039c84((s32 *)&dir, nx, ny, nz);
    return func_01ffe080(data_027e0070, start, &dir, 1, hit, 0x14000);
}

#pragma thumb on
/* The pad index stays in a register: it is compared at run time although it is constant. */
#pragma opt_propagation off
void func_02039c84(Cam_02039c84 *self)
{
    Mtx_02039c84 m;
    Mtx_02039c84 my;
    Mtx_02039c84 mx;
    Vec_02039c84 fwd;
    Vec_02039c84 up;
    Vec_02039c84 right;
    Vec_02039c84 start;
    Hit_02039c84 hit;
    s32 x, y;
    int pad;
    s32 scale;
    fx32 speed;
    fx32 s, c;

    if (self->f0) {
        return;
    }
    pad = 2;
    if (self->mode == 1) {
        x = TouchX_02039c84(pad);
        y = TouchY_02039c84(pad);
        if (x >= 0 && y >= 0) {
            if (data_02107be8) {
                data_02115118 = x;
                data_02115120 = y;
                data_02107be8 = 0;
            }
            scale = 0x20;
            if (Held_02039c84(pad, 6)) {
                scale = 0x40;
            }
            {
                s32 a = self->yaw - (x - data_02115118) * scale;
                s32 ly = data_02115120;
                self->yaw = a;
                self->pitch -= (y - ly) * scale;
            }
        } else {
            data_02107be8 = 1;
        }
        data_02115118 = x;
        data_02115120 = y;
        if (Held_02039c84(pad, 0)) {
            Vec_02039c84 t;
            Set_02039c84((s32 *)&t, 0, 0x1000, 0);
            AddEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 1)) {
            Vec_02039c84 t;
            Set_02039c84((s32 *)&t, 0, 0x1000, 0);
            SubEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 2)) {
            self->fovy -= 8;
        }
        if (Held_02039c84(pad, 3)) {
            self->fovy += 8;
        }
        c = (fx32)(func_020cdf58(self->yaw) >> 20);
        s = (fx32)(func_020cdef0(self->yaw) >> 20);
        func_020cc704(&my, s, c);
        c = (fx32)(func_020cdf58(self->pitch) >> 20);
        s = (fx32)(func_020cdef0(self->pitch) >> 20);
        func_020cc6e8(&mx, s, c);
        func_020ccb70(&mx, &my, &m);
        Neg_02039c84((s32 *)&fwd, &m.r[2]);
        Set_02039c84((s32 *)&up, m.r[1].x, m.r[1].y, m.r[1].z);
        Set_02039c84((s32 *)&right, m.r[0].x, m.r[0].y, m.r[0].z);
        if (Held_02039c84(pad, 6)) {
            speed = 0x40000;
        } else if (Held_02039c84(pad, 7)) {
            speed = 0x800;
        } else {
            speed = 0x8000;
        }
        if (Held_02039c84(pad, 9)) {
            Vec_02039c84 t;
            Scale_02039c84((s32 *)&t, &right, speed);
            SubEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 10)) {
            Vec_02039c84 t;
            Scale_02039c84((s32 *)&t, &right, speed);
            AddEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 11)) {
            Vec_02039c84 t;
            Scale_02039c84((s32 *)&t, &fwd, speed);
            AddEq_02039c84(&self->pos, &t);
        }
        if (Held_02039c84(pad, 12)) {
            Vec_02039c84 t;
            Scale_02039c84((s32 *)&t, &fwd, speed);
            SubEq_02039c84(&self->pos, &t);
        }
        {
            fx32 ax = fwd.x + self->pos.x;
            fx32 ay = fwd.y + self->pos.y;
            fx32 az = fwd.z + self->pos.z;
            fwd.x = ax;
            fwd.y = ay;
            fwd.z = az;
        }
        self->view.eye.x = self->pos.x;
        self->view.eye.y = self->pos.y;
        self->view.eye.z = self->pos.z;
        self->view.up.x = up.x;
        self->view.up.y = up.y;
        self->view.up.z = up.z;
        self->view.at.x = fwd.x;
        self->view.at.y = fwd.y;
        self->view.at.z = fwd.z;
        {
            Proj_02039c84 *p = data_027e0098;
            p->fovy = self->fovy;
            func_02039220(p);
        }
        if (data_027e006c != NULL && data_027e0070 != NULL) {
            if (Probe_02039c84(&self->pos, &start, &hit)) {
                func_02033168(data_027e0070, hit.f20);
            }
        }
    } else if (self->mode == 0) {
        self->view.eye.x = self->game.eye.x;
        self->view.eye.y = self->game.eye.y;
        self->view.eye.z = self->game.eye.z;
        self->view.up.x = self->game.up.x;
        self->view.up.y = self->game.up.y;
        self->view.up.z = self->game.up.z;
        self->view.at.x = self->game.at.x;
        self->view.at.y = self->game.at.y;
        self->view.at.z = self->game.at.z;
    }
}
#pragma opt_propagation reset
#pragma thumb reset
