// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109d64-0x02109d74
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebfc4 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebfc4 data_02109d64;
Statics_020ebfc4 data_02109d64 = {
    func_020cd8e8(func_020ce1a4(data_02109d64.pi = FxFromFloat(3.14159265f), data_02109d64.two), data_02109d64.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
