// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec2_02061098 {
    fx32 x;
    fx32 y;
    Vec2_02061098(fx32 x_, fx32 y_) : x(x_), y(y_) {}
};

struct Mtx_02061098 {
    fx32 m[3][3];
    fx32 tx;
    fx32 ty;
};

static inline fx32 Mul_02061098(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

extern "C" Vec2_02061098 Mtx43_TransformPoint2D(const Mtx_02061098 &m, const Vec2_02061098 &v) {
    return Vec2_02061098(m.tx + (Mul_02061098(v.x, m.m[0][0]) + Mul_02061098(v.y, m.m[1][0])),
                         m.ty + (Mul_02061098(v.x, m.m[0][1]) + Mul_02061098(v.y, m.m[1][1])));
}
