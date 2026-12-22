// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109570-0x02109580
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebe9c {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebe9c data_02109570;
Statics_020ebe9c data_02109570 = {
    func_020cd8e8(func_020ce1a4(data_02109570.pi = FxFromFloat(3.14159265f), data_02109570.two), data_02109570.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
