// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210909c-0x021090ac
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebd7c {
    fx32 full, two, pi, degToRad;
};

extern "C" {
extern Statics_020ebd7c sAngleConstants_AudioHash;
Statics_020ebd7c sAngleConstants_AudioHash = {
    FX_INT(360),
    FX_INT(2),
    FxFromFloat(3.14159265f),
    FX_Div(FX_Mul(sAngleConstants_AudioHash.pi, sAngleConstants_AudioHash.two), sAngleConstants_AudioHash.full),
};
}
