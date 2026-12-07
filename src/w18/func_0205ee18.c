// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVec_0205ee18 {
    s32 x, y, z;
    UnkVec_0205ee18(const UnkVec_0205ee18 &o) : x(o.x), y(o.y), z(o.z) {}
};

extern "C" {

s32 func_0205ec2c(u32 a, u32 b, u32 c, u32 d, UnkVec_0205ee18 v);

s32 func_0205ee18(u32 a, u32 b, UnkVec_0205ee18 v) {
    return func_0205ec2c(a, b, 0, 1, v);
}

}

#pragma thumb reset
