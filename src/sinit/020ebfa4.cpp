// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109c68-0x02109c84
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebfa4 {
    fx32 unk00, unk04, unk08, degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebfa4 data_02109c68;
Statics_020ebfa4 data_02109c68 = {
    0,
    0,
    FX_INT(1),
    func_020cd8e8(func_020ce1a4(data_02109c68.pi = FxFromFloat(3.14159265f), data_02109c68.two), data_02109c68.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
