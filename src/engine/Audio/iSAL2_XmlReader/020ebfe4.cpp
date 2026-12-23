// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109e10-0x02109e20
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebfe4 {
    fx32 pi, full, degToRad, two;
};

extern "C" {
extern Statics_020ebfe4 sAngleConstants_iSAL2_XmlReader;
Statics_020ebfe4 sAngleConstants_iSAL2_XmlReader = {
    FxFromFloat(3.14159265f),
    FX_INT(360),
    FX_Div(FX_Mul(sAngleConstants_iSAL2_XmlReader.pi, sAngleConstants_iSAL2_XmlReader.two), sAngleConstants_iSAL2_XmlReader.full),
    FX_INT(2),
};
}
