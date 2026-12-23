// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02103adc-0x02103aec
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ea774 {
    fx32 two, full, degToRad, pi;
};

extern "C" {
extern Statics_020ea774 sAngleConstants_ResultsPanel;
Statics_020ea774 sAngleConstants_ResultsPanel = {
    FX_INT(2),
    FX_INT(360),
    FX_Div(FX_Mul(sAngleConstants_ResultsPanel.pi = FxFromFloat(3.14159265f), sAngleConstants_ResultsPanel.two), sAngleConstants_ResultsPanel.full),
    0,
};
}
