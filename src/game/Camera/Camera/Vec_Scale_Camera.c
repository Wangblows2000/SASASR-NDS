// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkStruct_02011528_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    UnkStruct_02011528_Vec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
};

static inline fx32 Mul_02011528(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

extern "C" UnkStruct_02011528_Vec Vec_Scale_Camera(const UnkStruct_02011528_Vec &v, const fx32 &s) {
    return UnkStruct_02011528_Vec(Mul_02011528(v.x, s), Mul_02011528(v.y, s), Mul_02011528(v.z, s));
}
