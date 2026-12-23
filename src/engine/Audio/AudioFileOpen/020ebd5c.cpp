// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109084-0x02109094
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebd5c {
    fx32 degToRad, full, two, pi;
};

extern "C" {
extern Statics_020ebd5c sAngleConstants_AudioFileOpen;
Statics_020ebd5c sAngleConstants_AudioFileOpen = {
    FX_Div(FX_Mul(sAngleConstants_AudioFileOpen.pi = FxFromFloat(3.14159265f), sAngleConstants_AudioFileOpen.two), sAngleConstants_AudioFileOpen.full),
    FX_INT(360),
    FX_INT(2),
    0,
};
}
