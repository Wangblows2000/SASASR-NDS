// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109d64-0x02109d74
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebfc4 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebfc4 sAngleConstants_iSAL1_Streamer_DS;
Statics_020ebfc4 sAngleConstants_iSAL1_Streamer_DS = {
    FX_Div(FX_Mul(sAngleConstants_iSAL1_Streamer_DS.pi = FxFromFloat(3.14159265f), sAngleConstants_iSAL1_Streamer_DS.two), sAngleConstants_iSAL1_Streamer_DS.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
