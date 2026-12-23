// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210a0a8-0x0210a0b8
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ec004 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ec004 sAngleConstants_iSAL2_Noise;
Statics_020ec004 sAngleConstants_iSAL2_Noise = {
    FX_Div(FX_Mul(sAngleConstants_iSAL2_Noise.pi = FxFromFloat(3.14159265f), sAngleConstants_iSAL2_Noise.two), sAngleConstants_iSAL2_Noise.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
