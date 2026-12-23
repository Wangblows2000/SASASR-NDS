// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109718-0x02109728
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf24 {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebf24 sAngleConstants_iSAL1_XmlReader;
Statics_020ebf24 sAngleConstants_iSAL1_XmlReader = {
    FX_Div(FX_Mul(sAngleConstants_iSAL1_XmlReader.pi = FxFromFloat(3.14159265f), sAngleConstants_iSAL1_XmlReader.two), sAngleConstants_iSAL1_XmlReader.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
