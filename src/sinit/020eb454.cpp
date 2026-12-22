// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02106c28-0x02106c38
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020eb454 {
    fx32 pi, two, degToRad, full;
};

extern "C" {
extern Statics_020eb454 data_02106c28;
Statics_020eb454 data_02106c28 = {
    FxFromFloat(3.14159265f),
    FX_INT(2),
    func_020cd8e8(func_020ce1a4(data_02106c28.pi, data_02106c28.two), data_02106c28.full),
    FX_INT(360),
};
}
