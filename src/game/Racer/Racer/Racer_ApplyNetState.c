// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0202c660;
typedef struct { s32 m[9]; } Mtx_0202c660;

typedef struct {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 f8 : 5;
    u32 f13 : 6;
    u32 f19 : 2;
    u32 f21 : 2;
    u32 f23 : 2;
    u32 f25 : 2;
    u32 f27 : 5;
} Bits_0202c660;

typedef struct {
    u32 f0 : 9;
    u32 rest : 23;
} Bits38_0202c660;

typedef struct {
    Vec_0202c660 pos;
    Vec_0202c660 vel;
    Vec_0202c660 rot;
    s32 q[4];
    Bits_0202c660 fl;
    Bits38_0202c660 f38;
} State_0202c660;

typedef struct {
    u8 pad0[4];
    Vec_0202c660 pos;       /* 0x04 */
    Mtx_0202c660 m10;       /* 0x10 */
    u8 pad34[0x50 - 0x34];
    Vec_0202c660 f50;       /* 0x50 */
    u8 pad5c[0xd8 - 0x5c];
    Mtx_0202c660 fd8;       /* 0xd8 */
    u8 padfc[0x120 - 0xfc];
    u8 f120;
    u8 pad121[0x664 - 0x121];
    s32 f664;
    u8 pad668[0x72c - 0x668];
    s32 f72c;
    u8 pad730[0x814 - 0x730];
    s32 f814;
    u8 pad818[0x845 - 0x818];
    u8 f845;
    u8 pad846[0x858 - 0x846];
    u8 f858;
    u8 pad859[0x85c - 0x859];
    s32 f85c;
    u8 pad860[0x870 - 0x860];
    u8 f870;
    u8 pad871[0x874 - 0x871];
    s32 f874;
    s32 f878;
    u8 pad87c;
    u8 f87d;
    u8 pad87e[2];
    s32 f880;
    s32 f884;
    Vec_0202c660 f888;
    u8 f894;
    u8 f895;
    u8 f896;
    u8 pad897[0x8c0 - 0x897];
    u8 f8c0;
    u8 pad8c1[0x91c - 0x8c1];
    s32 f91c;
    u8 pad920[0x938 - 0x920];
    s32 f938;
    u8 pad93c[0x958 - 0x93c];
    s32 f958;
    u8 pad95c[0x9dc - 0x95c];
    Mtx_0202c660 m9dc;
    u8 pada00[0xa0c - 0xa00];
    Mtx_0202c660 ma0c;
    u8 pada30[0xb61 - 0xa30];
    u8 fb61;
    u8 padb62[0xba8 - 0xb62];
    Vec_0202c660 fba8;
    Mtx_0202c660 fbb4;
} Racer_0202c660;

typedef struct { u8 pad0[8]; s32 f8; } P3_0202c660;
typedef struct { u8 pad0[0x20]; s32 f20; } P1_0202c660;

extern P3_0202c660 data_02105d50;
extern P1_0202c660 data_02105ed0;

extern "C" {
void Vehicle_ResetMotion(Racer_0202c660 *r);
BOOL Pickup_FiresOnPress(s32 v);
void Racer_SetPickup(Racer_0202c660 *r, s32 v, s32 f);
void MTX_Transpose33_(const Mtx_0202c660 *src, Mtx_0202c660 *dst);
void Mtx33_Mul(const Mtx_0202c660 *a, const Mtx_0202c660 *b, Mtx_0202c660 *out);
void VEC_Normalize(const Vec_0202c660 *src, Vec_0202c660 *dst);
}

static inline s32 Abs_0202c660(s32 v) { return v < 0 ? -v : v; }
#define MAX_0202c660(a, b) ((a) >= (b) ? (a) : (b))

static inline void VecSet_0202c660(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void VSub_0202c660(const Vec_0202c660 *a, const Vec_0202c660 *b, s32 *out)
{
    VecSet_0202c660(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void Copy_0202c660(s32 *d, const s32 *a)
{
    d[0] = a[0];
    d[1] = a[1];
    d[2] = a[2];
}

static inline BOOL Busy_0202c660(Racer_0202c660 *r)
{
    return r->f814 == 2 || r->f814 == 1;
}

static inline void Warp_0202c660(Racer_0202c660 *o, Vec_0202c660 *pos, Mtx_0202c660 *m)
{
    o->pos.x = pos->x;
    o->pos.y = pos->y;
    o->pos.z = pos->z;
    o->ma0c = *m;
    o->m9dc = o->ma0c;
    o->m10 = o->m9dc;
    Vehicle_ResetMotion(o);
}

#pragma thumb on
extern "C" void Racer_ApplyNetState(Racer_0202c660 *r, Vec_0202c660 *a, Vec_0202c660 *b, Mtx_0202c660 *m, State_0202c660 *st, s32 d)
{
    Vec_0202c660 diff;
    Mtx_0202c660 inv;
    Mtx_0202c660 out;
    s32 dx, dy, dz;
    s32 n;

    (void)((*(vu16 *)0x04000130 | *(vu16 *)0x02ffffa8) ^ 0x2fff);
    dx = Abs_0202c660(a->x - r->pos.x);
    dy = Abs_0202c660(a->y - r->pos.y);
    dz = Abs_0202c660(a->z - r->pos.z);
    if (MAX_0202c660(dx, MAX_0202c660(dy, dz)) > data_02105d50.f8) {
        Warp_0202c660(r, b, m);
    }
    { Vec_0202c660 *p = &r->f50; VSub_0202c660(a, p, (s32 *)&diff); }
    MTX_Transpose33_(&r->fd8, &inv);
    Mtx33_Mul(&inv, m, &out);
    if (st->fl.b1) {
        if (r->fb61 == 0) {
            Vec_0202c660 v;
            Vec_0202c660 side;
            Vec_0202c660 up;
            Copy_0202c660((s32 *)&v, &out.m[6]);
            v.y = 0;
            VEC_Normalize(&v, &v);
            VecSet_0202c660((s32 *)&side, v.z, v.y, -v.x);
            VecSet_0202c660((s32 *)&up, 0, 0x1000, 0);
            VecSet_0202c660(&out.m[0], side.x, side.y, side.z);
            VecSet_0202c660(&out.m[3], up.x, up.y, up.z);
            VecSet_0202c660(&out.m[6], v.x, v.y, v.z);
        }
        r->f664 = 0;
        r->f120 = 1;
    }
    r->fba8 = diff;
    r->fbb4 = out;
    r->f8c0 = st->fl.b0 ? 1 : 0;
    r->f85c = st->f38.f0;
    r->f845 = st->fl.b3 ? 1 : 0;
    if (st->fl.b6) {
        if (!Busy_0202c660(r)) {
            if (data_02105ed0.f20) {
                r->f91c = r->f72c;
            } else if (r->f91c < 1) {
                r->f91c = 1;
            }
            if (st->fl.b7) {
                r->f814 = 1;
            } else if (r->f814 == 1) {
                r->f814 = 0;
            }
        }
    } else if (Busy_0202c660(r)) {
        r->f91c = 0;
        if (r->f814 == 1) {
            r->f814 = 0;
        }
    }
    if (st->fl.f13 != 0x3f) {
        if (r->f874 > 0) {
            return;
        }
        r->f878 = st->fl.f19;
        r->f880 = st->fl.f13;
        n = st->fl.f27 + d;
        r->f938 = st->fl.f8;
        r->f858 = st->fl.b5 ? 1 : 0;
        r->f884 = n;
        r->f888.x = b->x;
        r->f888.y = b->y;
        r->f888.z = b->z;
        r->f894 = st->fl.f21;
        r->f895 = st->fl.f23;
        r->f896 = st->fl.f25;
        if (Pickup_FiresOnPress(r->f938) || r->f958 > 0) {
            r->f870 = 1;
            r->f87d = 0;
        } else {
            r->f870 = 0;
            r->f87d = 1;
        }
    } else {
        if (st->fl.f8 != r->f938 || st->fl.f19 != r->f878) {
            Racer_SetPickup(r, st->fl.f8, 1);
            r->f878 = st->fl.f19;
        }
        r->f870 = 0;
        r->f87d = 0;
        r->f880 = 0;
    }
}
#pragma thumb reset
