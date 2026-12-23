// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021096dc-0x021096ec
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf04 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebf04 sAngleConstants_iSAL1_Item;
Statics_020ebf04 sAngleConstants_iSAL1_Item = {
    FX_Div(FX_Mul(sAngleConstants_iSAL1_Item.pi = FxFromFloat(3.14159265f), sAngleConstants_iSAL1_Item.two), sAngleConstants_iSAL1_Item.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
