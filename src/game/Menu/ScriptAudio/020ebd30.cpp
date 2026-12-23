// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210843c-0x0210844c
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebd30 {
    fx32 full, two, pi, degToRad;
};

extern "C" {
extern Statics_020ebd30 sAngleConstants_ScriptAudio;
Statics_020ebd30 sAngleConstants_ScriptAudio = {
    FX_INT(360),
    FX_INT(2),
    FxFromFloat(3.14159265f),
    FX_Div(FX_Mul(sAngleConstants_ScriptAudio.pi, sAngleConstants_ScriptAudio.two), sAngleConstants_ScriptAudio.full),
};
}
