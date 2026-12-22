// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210413c-0x0210414c
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020eaaf8 {
    fx32 pi, degToRad, full, two;
};

extern "C" {
extern Statics_020eaaf8 data_0210413c;
Statics_020eaaf8 data_0210413c = {
    FxFromFloat(3.14159265f),
    func_020cd8e8(func_020ce1a4(data_0210413c.pi, data_0210413c.two), data_0210413c.full),
    FX_INT(360),
    FX_INT(2),
};
}
