#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_02033668;

typedef struct {
    u16 v[3];
    u8 pad6[6];
    u16 attr;
    u8 padE[2];
} Tri_02033668;

typedef struct {
    u16 n;
    u8 pad2[0x12];
    u16 idx[1];
} List_02033668;

typedef struct {
    u8 pad0[0x230];
    Vec_02033668 *f230;
    u8 pad234[4];
    Tri_02033668 *tris;
    u8 pad23c[8];
    s32 f244[2];
    s32 f24c[2];
    List_02033668 *grid[48][48];
} Obj_02033668;

typedef struct {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
} G_027e011c_02033668;

typedef struct {
    u8 pad0[0x2038];
    s32 f2038;
    s32 f203c;
    s32 f2040;
} W_02033668;

typedef struct {
    u8 pad0[0x234];
    Vec_02033668 *verts;
} V_02033668;

extern u8 *data_027e0064;
extern G_027e011c_02033668 data_027e011c;
extern u8 data_027e0124[];
extern W_02033668 *data_027e0188;
extern u8 data_020ec77c[];
extern Vec_02033668 data_02107b84;
extern V_02033668 *data_02114ed8;

void func_020d5158(void *src, void *dst);
void func_020393a8(void);
void func_020c6050(void);
fx32 func_020ce1bc(fx32 a, s64 b);

static inline void SetScale_02033668(Vec_02033668 *v)
{
    s32 *a = (s32 *)v;
    s32 y = a[1], z = a[2], x = a[0];
    data_027e011c.f38 = x >> 3;
    data_027e011c.f3c = y >> 3;
    data_027e011c.f40 = z >> 3;
}

static inline void SetTrans_02033668(Vec_02033668 *v)
{
    s32 *a = (s32 *)v;
    s32 y = a[1], z = a[2], x = a[0];
    data_027e011c.f2c = x >> 3;
    data_027e011c.f30 = y >> 3;
    data_027e011c.f34 = z >> 3;
}

static inline void Shr9_02033668(s32 *out, const Vec_02033668 *v)
{
    s32 z = v->z >> 9;
    s32 y = v->y >> 9;
    s32 x = v->x >> 9;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_02033668(s32 *out, const Vec_02033668 *a, const Vec_02033668 *b)
{
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Color_02033668(u32 c)
{
    *(vu32 *)0x04000480 = c;
}

static inline void Vtx_02033668(s16 x, s16 y, s16 z)
{
    *(vu32 *)0x0400048c = (u32)(u16)x | ((u32)(u16)y << 16);
    *(vu32 *)0x0400048c = (u32)(u16)z;
}

#pragma thumb on

void func_02033668(Obj_02033668 *o)
{
    Vec_02033668 p0;
    Vec_02033668 p1;
    Vec_02033668 p2;
    Vec_02033668 scale;
    Vec_02033668 s1;
    Vec_02033668 s2;
    u32 c0;
    s32 x0;
    s32 x1;
    s32 z1;
    s32 z0;
    s32 x;
    u16 *ids;
    s32 i;
    u32 c1;
    u32 c2;
    Tri_02033668 *tri;
    s32 cx;
    s32 cz;

    if (data_027e0064[0xbd2] == 0) {
        return;
    }
    scale.x = 0x1000000;
    scale.y = 0x1000000;
    scale.z = 0x1000000;
    SetScale_02033668(&scale);
    func_020d5158(data_020ec77c, data_027e0124);
    SetTrans_02033668(&data_02107b84);
    func_020393a8();
    func_020c6050();
    *(vu32 *)0x040004a4 = 0x011f00c0;
    *(vu32 *)0x040004a8 = 0x900000;
    *(vu32 *)0x040004c4 = 0;
    cx = func_020ce1bc(data_027e0188->f2038 - o->f230->x, *(s64 *)o->f244) >> 12;
    cz = func_020ce1bc(data_027e0188->f2040 - o->f230->z, *(s64 *)o->f24c) >> 12;
    x0 = cx - 4;
    z0 = cz - 4;
    x1 = cx + 4;
    z1 = cz + 4;
    if (x0 < 0) {
        x0 = 0;
    }
    if (x0 >= 48) {
        x0 = 47;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (z0 >= 48) {
        z0 = 47;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (x1 >= 48) {
        x1 = 47;
    }
    if (z1 < 0) {
        z1 = 0;
    }
    if (z1 >= 48) {
        z1 = 47;
    }
    *(vu32 *)0x04000500 = 0;
    for (; z0 <= z1; z0++) {
        for (x = x0; x <= x1; x++) {
            List_02033668 *list;
            ids = o->grid[x][z0]->idx;
            list = o->grid[x][z0];
            for (i = 0; i < list->n; i++) {
                tri = &o->tris[ids[i]];
                switch (1 << ((tri->attr & 0xff00) >> 8)) {
                case 1:
                    c0 = 0x7ed6;
                    c1 = 0x7def;
                    c2 = 0x7d08;
                    break;
                case 2:
                    c0 = 0x1f;
                    c1 = 0x16;
                    c2 = 0xf;
                    break;
                case 4:
                    c0 = 0x7c1f;
                    c1 = 0x5816;
                    c2 = 0x3c0f;
                    break;
                default:
                    c0 = 0x3e0;
                    c1 = 0x2c0;
                    c2 = 0x1e0;
                    break;
                }
                Shr9_02033668((s32 *)&p0, &data_02114ed8->verts[tri->v[0]]);
                Add_02033668((s32 *)&s1, &data_02114ed8->verts[tri->v[0]], &data_02114ed8->verts[tri->v[1]]);
                Shr9_02033668((s32 *)&p1, &s1);
                Add_02033668((s32 *)&s2, &data_02114ed8->verts[tri->v[0]], &data_02114ed8->verts[tri->v[2]]);
                Shr9_02033668((s32 *)&p2, &s2);
                Color_02033668(c0);
                Vtx_02033668(p0.x, p0.y, p0.z);
                Color_02033668(c1);
                Vtx_02033668(p1.x, p1.y, p1.z);
                Color_02033668(c2);
                Vtx_02033668(p2.x, p2.y, p2.z);
            }
        }
    }
    *(vu32 *)0x04000504 = 0;
}

#pragma thumb reset
