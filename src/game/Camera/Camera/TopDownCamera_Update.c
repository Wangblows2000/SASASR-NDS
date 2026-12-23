// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

static inline fx32 FxMul_0201218c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201218c {
    fx32 x, y, z;
};

typedef struct {
    Vec_0201218c r[3];
} Mtx_0201218c;

typedef struct {
    u8 pad0[4];
    Vec_0201218c pos;
    Mtx_0201218c mtx;
} Cam_0201218c;

typedef struct {
    u8 pad0[0x24];
    Cam_0201218c *f24;
} Sub_0201218c;

typedef struct {
    u8 pad0[4];
    Sub_0201218c *f4;
} UnkStruct_0201218c;

typedef struct {
    u8 pad0[0x30];
    fx32 f30;
    fx32 f34;
    u8 pad38[0x48 - 0x38];
    fx32 f48;
} Param_0201218c;

extern "C" {
extern Param_0201218c data_02103ff4;
void TopDownCamera_Update(UnkStruct_0201218c *self, Vec_0201218c *eye, Vec_0201218c *at, Vec_0201218c *dir, fx32 *out);
}

#pragma thumb on

static inline void Scale_0201218c(s32 *out, const Vec_0201218c *v, fx32 s)
{
    fx32 z = FxMul_0201218c(v->z, s);
    fx32 y = FxMul_0201218c(v->y, s);
    fx32 x = FxMul_0201218c(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201218c(s32 *out, const Vec_0201218c *a, const Vec_0201218c *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void TopDownCamera_Update(UnkStruct_0201218c *self, Vec_0201218c *eye, Vec_0201218c *at, Vec_0201218c *dir, fx32 *out)
{
    Cam_0201218c *cam = self->f4->f24;
    Mtx_0201218c m = cam->mtx;
    Vec_0201218c up;
    Vec_0201218c t2;
    Vec_0201218c t1;
    Vec_0201218c back;
    Vec_0201218c t3;
    Vec_0201218c fwd;

    *dir = m.r[2];
    {
        const Mtx_0201218c *mp = &cam->mtx;
        const Vec_0201218c *row = &mp->r[1];
        Scale_0201218c((s32 *)&up, row, data_02103ff4.f34);
    }
    Scale_0201218c((s32 *)&back, dir, data_02103ff4.f30);
    Add_0201218c((s32 *)&t1, &cam->pos, &up);
    Add_0201218c((s32 *)&t2, &t1, &back);
    *eye = t2;
    Scale_0201218c((s32 *)&fwd, dir, data_02103ff4.f48);
    Add_0201218c((s32 *)&t3, &cam->pos, &fwd);
    *at = t3;
    *out = 0x1e000;
}

#pragma thumb reset
