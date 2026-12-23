// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021031c0-0x021031d0
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ea714 {
    fx32 pi, full, degToRad, two;
};

extern "C" {
extern Statics_020ea714 sAngleConstants_Hud;
Statics_020ea714 sAngleConstants_Hud = {
    FxFromFloat(3.14159265f),
    FX_INT(360),
    FX_Div(FX_Mul(sAngleConstants_Hud.pi, sAngleConstants_Hud.two), sAngleConstants_Hud.full),
    FX_INT(2),
};
}
