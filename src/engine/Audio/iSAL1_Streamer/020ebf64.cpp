// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021098b0-0x021098c0
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf64 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebf64 sAngleConstants_iSAL1_Streamer;
Statics_020ebf64 sAngleConstants_iSAL1_Streamer = {
    FX_Div(FX_Mul(sAngleConstants_iSAL1_Streamer.pi = FxFromFloat(3.14159265f), sAngleConstants_iSAL1_Streamer.two), sAngleConstants_iSAL1_Streamer.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
