// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021092f4-0x02109304
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebe3c {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebe3c sAngleConstants_AudioUtil;
Statics_020ebe3c sAngleConstants_AudioUtil = {
    FX_Div(FX_Mul(sAngleConstants_AudioUtil.pi = FxFromFloat(3.14159265f), sAngleConstants_AudioUtil.two), sAngleConstants_AudioUtil.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
