// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109248-0x02109258
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebddc {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebddc sAngleConstants_AudioMemory;
Statics_020ebddc sAngleConstants_AudioMemory = {
    FX_Div(FX_Mul(sAngleConstants_AudioMemory.pi = FxFromFloat(3.14159265f), sAngleConstants_AudioMemory.two), sAngleConstants_AudioMemory.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
