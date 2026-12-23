// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109668-0x02109678
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebee4 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebee4 sAngleConstants_iSAL1_Group;
Statics_020ebee4 sAngleConstants_iSAL1_Group = {
    FX_Div(FX_Mul(sAngleConstants_iSAL1_Group.pi = FxFromFloat(3.14159265f), sAngleConstants_iSAL1_Group.two), sAngleConstants_iSAL1_Group.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
