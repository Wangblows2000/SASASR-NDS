// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021092d4-0x021092e4
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebe1c {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebe1c sAngleConstants_AudioFile;
Statics_020ebe1c sAngleConstants_AudioFile = {
    FX_Div(FX_Mul(sAngleConstants_AudioFile.pi = FxFromFloat(3.14159265f), sAngleConstants_AudioFile.two), sAngleConstants_AudioFile.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
