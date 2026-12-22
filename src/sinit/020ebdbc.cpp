// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109238-0x02109248
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebdbc {
    fx32 full, two, pi, degToRad;
};

extern "C" {
extern Statics_020ebdbc data_02109238;
Statics_020ebdbc data_02109238 = {
    FX_INT(360),
    FX_INT(2),
    FxFromFloat(3.14159265f),
    func_020cd8e8(func_020ce1a4(data_02109238.pi, data_02109238.two), data_02109238.full),
};
}
