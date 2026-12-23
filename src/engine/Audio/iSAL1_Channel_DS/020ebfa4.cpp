// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109c68-0x02109c84
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebfa4 {
    fx32 unk00, unk04, unk08, degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebfa4 sChannelDsConstants;
Statics_020ebfa4 sChannelDsConstants = {
    0,
    0,
    FX_INT(1),
    FX_Div(FX_Mul(sChannelDsConstants.pi = FxFromFloat(3.14159265f), sChannelDsConstants.two), sChannelDsConstants.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
