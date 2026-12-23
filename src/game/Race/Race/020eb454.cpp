// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02106c28-0x02106c38
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020eb454 {
    fx32 pi, two, degToRad, full;
};

extern "C" {
extern Statics_020eb454 sAngleConstants_Race;
Statics_020eb454 sAngleConstants_Race = {
    FxFromFloat(3.14159265f),
    FX_INT(2),
    FX_Div(FX_Mul(sAngleConstants_Race.pi, sAngleConstants_Race.two), sAngleConstants_Race.full),
    FX_INT(360),
};
}
