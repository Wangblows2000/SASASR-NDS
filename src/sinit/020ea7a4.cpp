// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02103db4-0x02103dcc
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ea7a4 {
    fx32 pi, unk04, unk08, degToRad, full, two;
};

extern "C" {
extern Statics_020ea7a4 data_02103db4;
Statics_020ea7a4 data_02103db4 = {
    FxFromFloat(3.14159265f),
    FX_INT(12),
    FX_INT(20),
    func_020cd8e8(func_020ce1a4(data_02103db4.pi, data_02103db4.two), data_02103db4.full),
    FX_INT(360),
    FX_INT(2),
};
}
