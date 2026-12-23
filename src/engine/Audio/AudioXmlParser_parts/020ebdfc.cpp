// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109258-0x02109268
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebdfc {
    fx32 pi, two, degToRad, full;
};

extern "C" {
extern Statics_020ebdfc sAngleConstants_AudioXmlParser;
Statics_020ebdfc sAngleConstants_AudioXmlParser = {
    FxFromFloat(3.14159265f),
    FX_INT(2),
    FX_Div(FX_Mul(sAngleConstants_AudioXmlParser.pi, sAngleConstants_AudioXmlParser.two), sAngleConstants_AudioXmlParser.full),
    FX_INT(360),
};
}
