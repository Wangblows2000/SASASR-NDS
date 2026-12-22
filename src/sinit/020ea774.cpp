// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02103adc-0x02103aec
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ea774 {
    fx32 two, full, degToRad, pi;
};

extern "C" {
extern Statics_020ea774 data_02103adc;
Statics_020ea774 data_02103adc = {
    FX_INT(2),
    FX_INT(360),
    func_020cd8e8(func_020ce1a4(data_02103adc.pi = FxFromFloat(3.14159265f), data_02103adc.two), data_02103adc.full),
    0,
};
}
