// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec4_02061120 {
    fx32 x;
    fx32 y;
    fx32 z;
    fx32 w;
    Vec4_02061120(fx32 z_, fx32 x_, fx32 y_, fx32 w_) { x = x_; y = y_; z = z_; w = w_; }
};

struct Mtx_02061120 {
    fx32 m[4][3];
};

static inline fx32 Mul_02061120(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

extern "C" Vec4_02061120 Mtx43_TransformVec4(const Mtx_02061120 &m, const Vec4_02061120 &v) {
    return Vec4_02061120(Mul_02061120(v.w, m.m[3][2]) + (Mul_02061120(v.z, m.m[2][2]) + (Mul_02061120(v.x, m.m[0][2]) + Mul_02061120(v.y, m.m[1][2]))),
        Mul_02061120(v.w, m.m[3][0]) + (Mul_02061120(v.z, m.m[2][0]) + (Mul_02061120(v.x, m.m[0][0]) + Mul_02061120(v.y, m.m[1][0]))),
        Mul_02061120(v.w, m.m[3][1]) + (Mul_02061120(v.z, m.m[2][1]) + (Mul_02061120(v.x, m.m[0][1]) + Mul_02061120(v.y, m.m[1][1]))),
        Mul_02061120(v.w, 0x1000) + (Mul_02061120(v.z, 0x1000) + (Mul_02061120(v.x, 0x1000) + Mul_02061120(v.y, 0x1000))));
}
