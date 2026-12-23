// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkStruct_0201182c_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    UnkStruct_0201182c_Vec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
};

extern "C" UnkStruct_0201182c_Vec Vec_Sub_Camera(const UnkStruct_0201182c_Vec &a, const UnkStruct_0201182c_Vec &b) {
    return UnkStruct_0201182c_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}
