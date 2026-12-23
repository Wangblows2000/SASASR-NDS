// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109238-0x02109248
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebdbc {
    fx32 full, two, pi, degToRad;
};

extern "C" {
extern Statics_020ebdbc sAngleConstants_AudioMemoryFind;
Statics_020ebdbc sAngleConstants_AudioMemoryFind = {
    FX_INT(360),
    FX_INT(2),
    FxFromFloat(3.14159265f),
    FX_Div(FX_Mul(sAngleConstants_AudioMemoryFind.pi, sAngleConstants_AudioMemoryFind.two), sAngleConstants_AudioMemoryFind.full),
};
}
