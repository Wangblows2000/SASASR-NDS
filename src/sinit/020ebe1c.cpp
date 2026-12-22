// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021092d4-0x021092e4
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebe1c {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebe1c data_021092d4;
Statics_020ebe1c data_021092d4 = {
    func_020cd8e8(func_020ce1a4(data_021092d4.pi = FxFromFloat(3.14159265f), data_021092d4.two), data_021092d4.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
