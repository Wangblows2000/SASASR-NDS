// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    s32 x, y, z;
} Vec_0200be40;

typedef struct {
    u8 pad0[8];
    fx32 f8;
    u8 padc[0x24 - 0xc];
    fx32 f24;
    fx32 f28;
} Cam_0200be40;

typedef struct {
    fx32 m[4][4];
} Mtx44_0200be40;

typedef struct {
    fx32 m[4][3];
} Mtx43_0200be40;

extern Cam_0200be40 *data_027e0098;
typedef struct {
    u8 pad0[0x2038];
    Vec_0200be40 pos;
    Vec_0200be40 at;
    Vec_0200be40 up;
} G_0200be40;

extern G_0200be40 *data_027e0188;

static inline void Set_0200be40(Vec_0200be40 *d, fx32 x, fx32 y, fx32 z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Shr3_0200be40(Vec_0200be40 *d, const Vec_0200be40 *s)
{
    Set_0200be40(d, s->x >> 3, s->y >> 3, s->z >> 3);
}

extern s16 data_020fe5b8[];

void func_020cd588(fx32, fx32, fx32, fx32, fx32, fx32, Mtx44_0200be40 *);
void func_020cd08c(const Vec_0200be40 *cam, const Vec_0200be40 *up, const Vec_0200be40 *at, Mtx43_0200be40 *m);
void func_020ccff4(const Vec_0200be40 *v, const Mtx43_0200be40 *m, Vec_0200be40 *out);
void func_020cd9cc(fx32 d);
s64 func_020cd988(void);
fx32 func_020ce1bc(fx32 a, s64 b);
void func_020c6008(s32 *x1, s32 *y1, s32 *x2, s32 *y2);

#pragma thumb on
s32 func_0200be40(const Vec_0200be40 *p, s32 *ox, s32 *oy)
{
    Mtx44_0200be40 proj;
    Mtx43_0200be40 view;
    Vec_0200be40 cam;
    Vec_0200be40 at;
    Vec_0200be40 out;
    Vec_0200be40 v;
    Cam_0200be40 *c = data_027e0098;
    u16 idx;
    fx32 w, sx, sy;
    s64 inv;
    s32 px, py;
    s32 ret;
    s32 x1, y1, x2, y2;
    G_0200be40 *g;

    idx = (u16)(((s64)c->f8 * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    func_020cd588(data_020fe5b8[(idx >> 4) * 2], data_020fe5b8[(idx >> 4) * 2 + 1], 0x1555, c->f24, c->f28, 0xfec, &proj);
    g = data_027e0188;
    Shr3_0200be40(&cam, (Vec_0200be40 *)((u8 *)g + 0x2038));
    Shr3_0200be40(&at, (Vec_0200be40 *)((u8 *)g + 0x2038 + sizeof(Vec_0200be40)));
    func_020cd08c(&cam, (Vec_0200be40 *)((u8 *)g + 0x2038 + 2 * sizeof(Vec_0200be40)), &at, &view);
    Shr3_0200be40(&v, p);
    func_020ccff4(&v, &view, &out);
    w = (fx32)((s64)((u64)(s64)out.z * (u64)(s64)proj.m[2][3] + ((u64)(s64)out.x * (u64)(s64)proj.m[0][3] + (u64)(s64)out.y * (u64)(s64)proj.m[1][3])) >> 12);
    func_020cd9cc(w + proj.m[3][3]);
    px = (fx32)((s64)((u64)(s64)out.z * (u64)(s64)proj.m[2][0] + ((u64)(s64)out.x * (u64)(s64)proj.m[0][0] + (u64)(s64)out.y * (u64)(s64)proj.m[1][0])) >> 12);
    px += proj.m[3][0];
    py = (fx32)((s64)((u64)(s64)out.z * (u64)(s64)proj.m[2][1] + ((u64)(s64)out.x * (u64)(s64)proj.m[0][1] + (u64)(s64)out.y * (u64)(s64)proj.m[1][1])) >> 12);
    py += proj.m[3][1];
    inv = func_020cd988();
    sx = (func_020ce1bc(px, inv) + 0x1000) / 2;
    sy = (func_020ce1bc(py, inv) + 0x1000) / 2;
    ret = (sx < 0 || sy < 0 || sx > 0x1000 || sy > 0x1000);
    ret = -ret;
    func_020c6008(&x1, &y1, &x2, &y2);
    {
        s32 h = y2 - y1;
        s32 wd = x2 - x1;
        *ox = x1 + ((sx * wd + 0x800) >> 12);
        *oy = 0xbf - y1 - ((sy * h + 0x800) >> 12);
    }
    return ret;
}
#pragma thumb reset
#ifdef __cplusplus
}
#endif
