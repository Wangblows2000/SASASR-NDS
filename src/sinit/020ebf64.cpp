// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021098b0-0x021098c0
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf64 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebf64 data_021098b0;
Statics_020ebf64 data_021098b0 = {
    func_020cd8e8(func_020ce1a4(data_021098b0.pi = FxFromFloat(3.14159265f), data_021098b0.two), data_021098b0.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
