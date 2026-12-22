// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021047ac-0x021047c8
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020eacfc {
    fx32 unk00, unk04, unk08, degToRad, full, two, pi;
};

extern "C" {
extern Statics_020eacfc data_021047ac;
Statics_020eacfc data_021047ac = {
    0xc00,
    FX_INT(5),
    FX_INT(20),
    func_020cd8e8(func_020ce1a4(data_021047ac.pi = FxFromFloat(3.14159265f), data_021047ac.two), data_021047ac.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
