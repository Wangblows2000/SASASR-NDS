// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109258-0x02109268
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebdfc {
    fx32 pi, two, degToRad, full;
};

extern "C" {
extern Statics_020ebdfc data_02109258;
Statics_020ebdfc data_02109258 = {
    FxFromFloat(3.14159265f),
    FX_INT(2),
    func_020cd8e8(func_020ce1a4(data_02109258.pi, data_02109258.two), data_02109258.full),
    FX_INT(360),
};
}
