// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkStruct_020117b4_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    UnkStruct_020117b4_Vec() {}
    UnkStruct_020117b4_Vec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
};

extern "C" void func_020cdbe8(const UnkStruct_020117b4_Vec *src, UnkStruct_020117b4_Vec *dst);

extern "C" UnkStruct_020117b4_Vec func_020117b4(const UnkStruct_020117b4_Vec &v) {
    UnkStruct_020117b4_Vec t(v.x, v.y, v.z);
    func_020cdbe8(&t, &t);
    return UnkStruct_020117b4_Vec(t.x, t.y, t.z);
}
