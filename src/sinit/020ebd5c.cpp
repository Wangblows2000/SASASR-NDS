// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109084-0x02109094
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebd5c {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebd5c data_02109084;
Statics_020ebd5c data_02109084 = {
    func_020cd8e8(func_020ce1a4(data_02109084.pi = FxFromFloat(3.14159265f), data_02109084.two), data_02109084.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
