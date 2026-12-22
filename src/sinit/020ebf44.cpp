// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210982c-0x0210983c
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf44 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebf44 data_0210982c;
Statics_020ebf44 data_0210982c = {
    func_020cd8e8(func_020ce1a4(data_0210982c.pi = FxFromFloat(3.14159265f), data_0210982c.two), data_0210982c.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
