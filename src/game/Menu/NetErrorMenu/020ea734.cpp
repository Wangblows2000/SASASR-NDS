// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02103498-0x021034a8
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ea734 {
    fx32 full, pi, degToRad, two;
};

extern "C" {
extern Statics_020ea734 sAngleConstants_NetErrorMenu;
Statics_020ea734 sAngleConstants_NetErrorMenu = {
    FX_INT(360),
    FxFromFloat(3.14159265f),
    FX_Div(FX_Mul(sAngleConstants_NetErrorMenu.pi, sAngleConstants_NetErrorMenu.two), sAngleConstants_NetErrorMenu.full),
    FX_INT(2),
};
}
