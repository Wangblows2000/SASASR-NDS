// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021090ac-0x021090bc
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebd9c {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebd9c data_021090ac;
Statics_020ebd9c data_021090ac = {
    func_020cd8e8(func_020ce1a4(data_021090ac.pi = FxFromFloat(3.14159265f), data_021090ac.two), data_021090ac.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
