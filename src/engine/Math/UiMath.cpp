// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Math/UiMath.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx43.h"

typedef struct Mtx_02061098 Mtx_02061098;
typedef struct Mtx_02061120 Mtx_02061120;

struct Mtx_02061098 {
    fx32 m[3][3];
    fx32 tx;
    fx32 ty;
};

struct Mtx_02061120 {
    fx32 m[4][3];
};

void Mtx43_Concat(s32 p0, s32 p1, s32 p2) {
    MTX_Concat43((const Mtx43 *)p1, (const Mtx43 *)p2, (Mtx43 *)p0);
}

struct Vec2_02061098 {
    fx32 x;
    fx32 y;
    Vec2_02061098(fx32 x_, fx32 y_) : x(x_), y(y_) {}
};

static inline fx32 Mul_02061098(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

/* the callers pass the result pointer as the first argument; it may be &v */
extern "C" void Mtx43_TransformPoint2D(Vec2_02061098 *out, const Mtx_02061098 &m, const Vec2_02061098 &v) {
    *out = Vec2_02061098(m.tx + (Mul_02061098(v.x, m.m[0][0]) + Mul_02061098(v.y, m.m[1][0])),
                         m.ty + (Mul_02061098(v.x, m.m[0][1]) + Mul_02061098(v.y, m.m[1][1])));
}

struct Vec4_02061120 {
    fx32 x;
    fx32 y;
    fx32 z;
    fx32 w;
    Vec4_02061120(fx32 z_, fx32 x_, fx32 y_, fx32 w_) { x = x_; y = y_; z = z_; w = w_; }
};

static inline fx32 Mul_02061120(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

extern "C" void Mtx43_TransformVec4(Vec4_02061120 *out, const Mtx_02061120 &m, const Vec4_02061120 &v) {
    *out = Vec4_02061120(Mul_02061120(v.w, m.m[3][2]) + (Mul_02061120(v.z, m.m[2][2]) + (Mul_02061120(v.x, m.m[0][2]) + Mul_02061120(v.y, m.m[1][2]))),
        Mul_02061120(v.w, m.m[3][0]) + (Mul_02061120(v.z, m.m[2][0]) + (Mul_02061120(v.x, m.m[0][0]) + Mul_02061120(v.y, m.m[1][0]))),
        Mul_02061120(v.w, m.m[3][1]) + (Mul_02061120(v.z, m.m[2][1]) + (Mul_02061120(v.x, m.m[0][1]) + Mul_02061120(v.y, m.m[1][1]))),
        Mul_02061120(v.w, 0x1000) + (Mul_02061120(v.z, 0x1000) + (Mul_02061120(v.x, 0x1000) + Mul_02061120(v.y, 0x1000))));
}

