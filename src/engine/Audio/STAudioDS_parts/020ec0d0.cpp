// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210a49c-0x0210a4ac
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ec0d0 {
    fx32 full, two, pi, degToRad;
};

extern "C" {
extern Statics_020ec0d0 sAngleConstants_STAudioDS;
Statics_020ec0d0 sAngleConstants_STAudioDS = {
    FX_INT(360),
    FX_INT(2),
    FxFromFloat(3.14159265f),
    FX_Div(FX_Mul(sAngleConstants_STAudioDS.pi, sAngleConstants_STAudioDS.two), sAngleConstants_STAudioDS.full),
};
}
