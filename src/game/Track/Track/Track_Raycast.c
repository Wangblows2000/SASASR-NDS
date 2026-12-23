// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_01ffe080 {
    fx32 x, y, z;
    Vec_01ffe080() {}
    Vec_01ffe080 &operator=(const Vec_01ffe080 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

typedef struct {
    Vec_01ffe080 pos;
    fx32 fc;
    Vec_01ffe080 nrm;
    s32 f1c;
    s32 f20;
    u16 f24;
} Hit_01ffe080;

typedef struct {
    void *cell;
    u8 ok;
    Hit_01ffe080 hit;
} Cand_01ffe080;

typedef struct {
    u8 pad0[0x230];
    Vec_01ffe080 *f230;
    u8 pad234[0x244 - 0x234];
    s64 f244;
    s64 f24c;
    void *f254[48][48]; /* collision grid cells */
} World_01ffe080;

extern "C" {
u8 Track_RaycastCell(World_01ffe080 *w, void *cell, const Vec_01ffe080 *start, s32 *sh, const Vec_01ffe080 *dir, s32 a, Hit_01ffe080 *hit);
BOOL Track_Raycast(World_01ffe080 *w, const Vec_01ffe080 *start, const Vec_01ffe080 *dir, s32 a, Hit_01ffe080 *hit, fx32 len);
}

static inline fx32 FxMul_01ffe080(fx32 a, fx32 b) { return (fx32)(((s64)a * b + 0x800LL) >> 12); }
static inline s32 CellIdx_01ffe080(s32 d, s64 scale) { return (s32)((scale * d + 0x80000000LL) >> 32) >> 12; }

static inline void Set_01ffe080(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Ray cast: tests the up to four grid cells between start and start + dir * len, returns the nearest hit. */
BOOL Track_Raycast(World_01ffe080 *w, const Vec_01ffe080 *start, const Vec_01ffe080 *dir, s32 a, Hit_01ffe080 *hit, fx32 len)
{
    Cand_01ffe080 c[4];
    s32 sh[3];
    Vec_01ffe080 end;
    Vec_01ffe080 d;
    s32 x0, z0, x1, z1;
    s32 n, best, bestDist, i;

    Set_01ffe080(sh, start->x >> 3, start->y >> 3, start->z >> 3);
    x0 = CellIdx_01ffe080(start->x - w->f230->x, w->f244);
    z0 = CellIdx_01ffe080(start->z - w->f230->z, w->f24c);
    if (x0 < 0 || z0 < 0 || x0 >= 48 || z0 >= 48) {
        return FALSE;
    }
    Set_01ffe080((s32 *)&d, FxMul_01ffe080(dir->x, len), FxMul_01ffe080(dir->y, len), FxMul_01ffe080(dir->z, len));
    Set_01ffe080((s32 *)&end, start->x + d.x, start->y + d.y, start->z + d.z);
    x1 = CellIdx_01ffe080(end.x - w->f230->x, w->f244);
    z1 = CellIdx_01ffe080(end.z - w->f230->z, w->f24c);
    if (x1 < 0) x1 = 0;
    if (z1 < 0) z1 = 0;
    if (x1 >= 48) x1 = 47;
    if (z1 >= 48) z1 = 47;
    c[0].cell = w->f254[x0][z0];
    n = 1;
    if (x0 != x1 || z0 != z1) {
        c[1].cell = w->f254[x1][z1];
        n++;
        if (x0 != x1 && z0 != z1) {
            c[2].cell = w->f254[x0][z1];
            c[3].cell = w->f254[x1][z0];
            n += 2;
        }
    }
    bestDist = 0x7fffffff;
    best = -1;
    for (i = 0; i < n; i++) {
        c[i].ok = Track_RaycastCell(w, c[i].cell, start, sh, dir, a, &c[i].hit);
        if (c[i].ok && c[i].hit.fc < bestDist) {
            best = i;
            bestDist = c[i].hit.fc;
        }
    }
    if (best < 0) {
        return FALSE;
    }
    *hit = c[best].hit;
    return TRUE;
}
