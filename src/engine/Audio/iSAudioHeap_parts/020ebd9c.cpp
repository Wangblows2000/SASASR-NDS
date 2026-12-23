// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x021090ac-0x021090bc
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebd9c {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebd9c sAngleConstants_iSAudioHeap;
Statics_020ebd9c sAngleConstants_iSAudioHeap = {
    FX_Div(FX_Mul(sAngleConstants_iSAudioHeap.pi = FxFromFloat(3.14159265f), sAngleConstants_iSAudioHeap.two), sAngleConstants_iSAudioHeap.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
