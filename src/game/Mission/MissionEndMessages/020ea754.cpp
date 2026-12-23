// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02103a04-0x02103a14
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ea754 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ea754 sAngleConstants_MissionEndMessages;
Statics_020ea754 sAngleConstants_MissionEndMessages = {
    FX_Div(FX_Mul(sAngleConstants_MissionEndMessages.pi = FxFromFloat(3.14159265f), sAngleConstants_MissionEndMessages.two), sAngleConstants_MissionEndMessages.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
