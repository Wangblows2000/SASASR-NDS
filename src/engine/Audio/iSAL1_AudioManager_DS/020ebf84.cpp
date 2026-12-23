// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109944-0x02109954
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf84 {
    fx32 full, pi, two, degToRad;
};

extern "C" {
extern Statics_020ebf84 sAngleConstants_iSAL1_AudioManager_DS;
Statics_020ebf84 sAngleConstants_iSAL1_AudioManager_DS = {
    FX_INT(360),
    FxFromFloat(3.14159265f),
    FX_INT(2),
    FX_Div(FX_Mul(sAngleConstants_iSAL1_AudioManager_DS.pi, sAngleConstants_iSAL1_AudioManager_DS.two), sAngleConstants_iSAL1_AudioManager_DS.full),
};
}
