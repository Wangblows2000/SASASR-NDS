// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210413c-0x0210414c
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020eaaf8 {
    fx32 pi, degToRad, full, two;
};

extern "C" {
extern Statics_020eaaf8 sAngleConstants_MainLoop;
Statics_020eaaf8 sAngleConstants_MainLoop = {
    FxFromFloat(3.14159265f),
    FX_Div(FX_Mul(sAngleConstants_MainLoop.pi, sAngleConstants_MainLoop.two), sAngleConstants_MainLoop.full),
    FX_INT(360),
    FX_INT(2),
};
}
