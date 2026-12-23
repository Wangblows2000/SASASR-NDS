// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210982c-0x0210983c
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf44 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebf44 sAngleConstants_iSAL1_PlaybackItem;
Statics_020ebf44 sAngleConstants_iSAL1_PlaybackItem = {
    FX_Div(FX_Mul(sAngleConstants_iSAL1_PlaybackItem.pi = FxFromFloat(3.14159265f), sAngleConstants_iSAL1_PlaybackItem.two), sAngleConstants_iSAL1_PlaybackItem.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
