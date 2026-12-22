// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021031c0-0x021031d0
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ea714 {
    fx32 pi, full, degToRad, two;
};

extern "C" {
extern Statics_020ea714 data_021031c0;
Statics_020ea714 data_021031c0 = {
    FxFromFloat(3.14159265f),
    FX_INT(360),
    func_020cd8e8(func_020ce1a4(data_021031c0.pi, data_021031c0.two), data_021031c0.full),
    FX_INT(2),
};
}
