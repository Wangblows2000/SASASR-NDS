// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109e10-0x02109e20
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebfe4 {
    fx32 pi, full, degToRad, two;
};

extern "C" {
extern Statics_020ebfe4 data_02109e10;
Statics_020ebfe4 data_02109e10 = {
    FxFromFloat(3.14159265f),
    FX_INT(360),
    func_020cd8e8(func_020ce1a4(data_02109e10.pi, data_02109e10.two), data_02109e10.full),
    FX_INT(2),
};
}
