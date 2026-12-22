// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109718-0x02109728
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf24 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebf24 data_02109718;
Statics_020ebf24 data_02109718 = {
    func_020cd8e8(func_020ce1a4(data_02109718.pi = FxFromFloat(3.14159265f), data_02109718.two), data_02109718.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
